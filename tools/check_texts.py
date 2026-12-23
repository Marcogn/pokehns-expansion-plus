#!/usr/bin/env python3
"""Check the event texts of the HnS build for mistakes the compiler accepts.

The message box is 2 lines high and 27 tiles wide. A third line written with
\\n instead of \\l is drawn below the window, so the player never sees it; the
game builds and nothing warns. Checked for every text a script shows in the
message box (msgbox, message, trainerbattle...):

  row     \\n on the last line of the box: what follows is cut
  width   a line wider than the box, measured with the FONT_NORMAL widths of
          src/fonts.c
  double  the same word twice in a row ("in in water")
  end     a text with no "$": the printer runs into the next one

Usage: tools/check_texts.py [--all]     exit code 1 if something is found
  --all  also texts nobody shows in the box (unused, or for other windows)
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
BOX_WIDTH = 27 * 8  # sStandardTextBox_WindowTemplates, src/menu.c
BOX_ROWS = 2

# Doubled on purpose: laughs, cries and names.
DOUBLE_OK = {'la', 'hee', 'ha', 'heh', 'hah', 'ho', 'quag', 'vee', 'bye', 'no',
             'yes', 'very', 'so', 'go', 'oh', 'wah', 'hey', 'now', 'come', 'yeah'}

SHOW = re.compile(r'^\s*(?:msgbox|message\w*|trainerbattle\w*|dotrainerbattle\w*|'
                  r'waitmessage|vmessage|vmsgbox|loadword)\b(.*)')
LABEL = re.compile(r'^(\w+)::?')
STRING = re.compile(r'^\s*\.string\s+"((?:[^"\\]|\\.)*)"')


def read(path):
    with open(os.path.join(ROOT, path), encoding='utf-8') as f:
        return f.read()


def sources():
    out = glob.glob('data/maps/*_hns/scripts.inc', root_dir=ROOT)
    for d in ('data/scripts', 'data/text'):
        out += glob.glob(d + '/*.inc', root_dir=ROOT)
    # debug.inc: the font test is wide on purpose.
    return sorted(p for p in out if not p.endswith(('_frlg.inc', 'scripts/debug.inc')))


def glyph_widths():
    src = read('src/fonts.c')
    body = re.search(r'gFontNormalLatinGlyphWidths\[\]\s*=\s*\{(.*?)\};', src, re.S)[1]
    widths = [int(x) for x in re.findall(r'\d+', re.sub(r'//.*', '', body))]
    chars = {}
    for line in read('charmap.txt').splitlines():
        m = re.match(r"'(\\'|.)'\s*=\s*([0-9A-Fa-f]{2})\s*(?:@.*)?$", line)
        if m:
            chars.setdefault(m[1].lstrip('\\') or '\\', widths[int(m[2], 16)])
    return chars


def line_width(line, chars):
    # Placeholders ({PLAYER}, {STR_VAR_1}...) count zero: a line reported
    # here is too wide whatever they expand to.
    return sum(chars.get(c, 0) for c in re.sub(r'\{[^}]*\}', '', line))


def check(text, chars):
    if '$' not in text:
        yield 'end', 'no $ at the end'
    text = text.split('$')[0]
    row = 0
    for part in re.split(r'(\\[nlp])', text):
        if part == r'\p':
            row = 0
        elif part == r'\n':
            row += 1
            if row == BOX_ROWS:
                yield 'row', r'\n on the last line of the box: use \l or \p'
        elif part == r'\l':
            pass  # scrolls the box by one line: the cursor stays on its row
        elif part:
            width = line_width(part, chars)
            if width > BOX_WIDTH:
                yield 'width', f'{width} px of {BOX_WIDTH}: "{part}"'
    flat = re.sub(r'\\[nlp]', ' ', text)
    for m in re.finditer(r"(?<![\w'’-])([A-Za-z]+)\s+\1(?![\w'’-])", flat):
        if m[1].lower() not in DOUBLE_OK:
            yield 'double', f'"{m[0]}"'


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--all', action='store_true')
    args = ap.parse_args()

    chars = glyph_widths()
    texts, shown = [], set()
    for path in sources():
        cur = None
        known = []
        skip = []  # one entry per open #if: is this branch left out of HnS?
        for n, line in enumerate(read(path).splitlines(), 1):
            if re.match(r'#if', line):
                skip.append(bool(re.match(r'#if\s+(!\s*IS_HNS|IS_FRLG)\b', line)))
                hns = bool(re.match(r'#if\s+!?\s*(IS_HNS|IS_FRLG)\b', line))
                known.append(hns)
            elif line.startswith('#else') and known[-1]:
                skip[-1] = not skip[-1]
            elif line.startswith('#endif'):
                skip.pop()
                known.pop()
            if any(skip):
                continue
            if m := STRING.match(line):
                if cur:
                    cur[3] += m[1]
                continue
            if m := LABEL.match(line):
                cur = [path, n, m[1], '']
                texts.append(cur)
            elif m := SHOW.match(line):
                shown.update(re.findall(r'\w+', m[1]))

    checked = found = 0
    for path, n, label, text in texts:
        if not text or not (args.all or label in shown):
            continue
        checked += 1
        for kind, what in check(text, chars):
            found += 1
            print(f'{path}:{n}: {kind}: {label}: {what}')
    if checked < 1000:
        sys.exit(f'only {checked} texts read: the parser no longer matches the scripts')
    print(f'{checked} texts checked, {found} problems')
    sys.exit(1 if found else 0)


if __name__ == '__main__':
    main()
