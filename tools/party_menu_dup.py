#!/usr/bin/env python3
"""The party menu exists twice (src/party_menu.c, src/swsh_party_menu.c).

A function that is the same in both lives in src/party_menu_shared.inc.c,
which each variant #includes at its end: the text is written once and
compiled once per variant, so symbols and ROM do not change
(docs/plans/party-menu-dedup.md, D1).

  party_menu_dup.py            list what is shared and what is still copied
  party_menu_dup.py --check    exit 1 if a function is copied in both
                               variants outside the shared file (CI)
  party_menu_dup.py --apply    move every copied function into the shared
                               file, declare the ones the variants still
                               call, and include the file at their end;
                               run again, it appends to the shared file

A function counts as copied when both variants define it at file level,
outside any #if, with the same signature line and the same body (lines
trimmed) AND every macro it uses (the tHP-style data[] names are #defined
between the functions) has the same definition at that point in both files:
the same text with another macro is another function. Functions inside an
#if, with a signature over several lines, or that differ stay where they are.
"""
import glob
import os
import re
import sys

CLASSIC = 'src/party_menu.c'
SWSH = 'src/swsh_party_menu.c'
SHARED = 'src/party_menu_shared.inc.c'
INCLUDE_LINE = '#include "party_menu_shared.inc.c"'
# swsh_party_menu.c is wrapped in this #if from line 99 to its last line.
WRAPPER = '#if SWSH_PARTY_MENU || PARTY_MENU_STYLE_OPTION'


def read(path):
    with open(path, encoding='utf-8') as f:
        return f.read().split('\n')


def parse(lines):
    """(functions by name, macro events). A function is at file level,
    outside any #if; an event is a #define/#undef there, at a line."""
    funcs, events = {}, []
    stack = []  # one entry per open #if: True for the wrapper
    i = 0
    while i < len(lines) - 1:
        line = lines[i]
        top = not any(not w for w in stack)
        if re.match(r'\s*#\s*if', line):
            stack.append(line.strip() == WRAPPER)
        elif re.match(r'\s*#\s*endif', line):
            stack.pop()
        m = re.match(r'\s*#\s*(define|undef)\s+(\w+)(.*)', line)
        if m and top:
            text, j = m.group(3), i
            while lines[j].rstrip().endswith('\\'):
                j += 1
                text += lines[j]
            events.append((i, m.group(1), m.group(2), re.sub(r'\s+', ' ', text).strip()))
            i = j + 1
            continue
        if (top and re.match(r'^[A-Za-z_][^;{}=]*\)\s*$', line)
                and not line.startswith(('if', 'for', 'while', 'switch', 'else'))
                and lines[i + 1].strip() == '{'):
            m = re.search(r'(\w+)\s*\(', line)
            depth, j = 0, i + 1
            while j < len(lines):
                depth += lines[j].count('{') - lines[j].count('}')
                if depth == 0:
                    break
                j += 1
            start = i
            # the comment right above the signature goes with it
            while start > 0 and re.match(r'^(//|/\*|\s\*)', lines[start - 1]):
                start -= 1
            body = '\n'.join(x.strip() for x in lines[i + 1:j + 1])
            funcs.setdefault(m.group(1), []).append(
                dict(name=m.group(1), sig=line.strip(), start=start, line=i,
                     end=j, body=body, static=line.startswith('static')))
            i = j
        i += 1
    return funcs, events


def macro_state(events, line):
    """name -> definition text effective at `line` (a missing name: none)."""
    state = {}
    for at, kind, name, text in events:
        if at >= line:
            break
        if kind == 'define':
            state[name] = text
        else:
            state.pop(name, None)
    return state


def used_macros(func, names, texts):
    """Macros in the function, and those their definitions bring in."""
    words = set(re.findall(r'\w+', func['sig'] + '\n' + func['body']))
    used, todo = set(), [w for w in words if w in names]
    while todo:
        w = todo.pop()
        if w in used:
            continue
        used.add(w)
        todo += [x for x in re.findall(r'\w+', texts.get(w, '')) if x in names and x not in used]
    return used


class Variants:
    def __init__(self):
        self.lines = {CLASSIC: read(CLASSIC), SWSH: read(SWSH)}
        self.funcs, self.events = {}, {}
        for path, lines in self.lines.items():
            f, e = parse(lines)
            self.funcs[path] = {n: v[0] for n, v in f.items() if len(v) == 1}
            self.events[path] = e
        self.names = {e[2] for ev in self.events.values() for e in ev}

    def copied(self):
        """Functions the two variants share, and those that differ only by a macro."""
        a, b = self.funcs[SWSH], self.funcs[CLASSIC]
        same, by_macro = [], []
        for n in a:
            if n not in b or a[n]['sig'] != b[n]['sig'] or a[n]['body'] != b[n]['body']:
                continue
            sa = macro_state(self.events[SWSH], a[n]['line'])
            sb = macro_state(self.events[CLASSIC], b[n]['line'])
            used = used_macros(a[n], self.names, {**sb, **sa})
            if all(sa.get(m) == sb.get(m) for m in used):
                same.append(n)
            else:
                by_macro.append(n)
        return same, by_macro

    def mid_file(self):
        """Macros a variant may not have at its end as the function saw them:
        redefined or #undef'd, or defined after the first function."""
        mid = set()
        for path in (CLASSIC, SWSH):
            first = min(f['start'] for f in self.funcs[path].values())
            count = {}
            for at, kind, name, _ in self.events[path]:
                count[name] = count.get(name, 0) + 1
                if kind == 'undef' or at > first:
                    mid.add(name)
            mid |= {n for n, c in count.items() if c > 1}
        return mid


def report():
    v = Variants()
    same, by_macro = v.copied()
    s = v.funcs[SWSH]
    print(f'{len(same)} functions are copied in {SWSH} and {CLASSIC} '
          f'(static {sum(s[n]["static"] for n in same)}, public {sum(not s[n]["static"] for n in same)})')
    print(f'{len(by_macro)} more have the same text and a different macro')
    return same


def check():
    v = Variants()
    same, _ = v.copied()
    ok = True
    for path in (CLASSIC, SWSH):
        if INCLUDE_LINE not in v.lines[path]:
            print(f'{path} does not include the shared file', file=sys.stderr)
            ok = False
    if same:
        print('Copied in both party menus, move to ' + SHARED + ' (party_menu_dup.py --apply):', file=sys.stderr)
        for n in sorted(same):
            print('  ' + n, file=sys.stderr)
        ok = False
    return 0 if ok else 1


def header_declares(name):
    pat = re.compile(r'\b%s\s*\(' % re.escape(name))
    for h in glob.glob('include/**/*.h', recursive=True):
        with open(h, encoding='utf-8', errors='replace') as f:
            if pat.search(f.read()):
                return True
    return False


def apply():
    v = Variants()
    same, _ = v.copied()
    if not same:
        print('Nothing to move.')
        return 0
    fs, fc = v.funcs[SWSH], v.funcs[CLASSIC]
    moved = sorted(same, key=lambda n: fs[n]['start'])
    mid = v.mid_file()

    # A second run appends to the file the first one wrote: rewriting it
    # would drop every function already moved.
    existing = read(SHARED) if os.path.exists(SHARED) else None
    shared = existing[:] if existing else [
        '// Functions the classic and the SwSh party menu share (docs/plans/party-menu-dedup.md).',
        '// Included at the end of party_menu.c and swsh_party_menu.c: each variant compiles',
        '// its own copy, so the symbols are the ones it had before. Not compiled on its own',
        '// (the Makefile skips *.inc.c). tools/party_menu_dup.py --check fails if a function',
        '// is written in both variants again. The #defines are the ones the variants had',
        '// between these functions; they are set again here because the variants end with',
        '// others.',
        '',
    ]
    state = {}  # the macros this file has set so far
    if existing:
        while shared and shared[-1].strip() == '':
            shared.pop()
        shared.append('')
        _, shared_events = parse(existing)
        state = macro_state(shared_events, len(existing))
    sa_events = v.events[SWSH]
    for n in moved:
        f = fs[n]
        sa = macro_state(sa_events, f['line'])
        for m in sorted(used_macros(f, v.names, sa)):
            if m in mid and m in sa and state.get(m) != sa[m]:
                shared += [f'#undef {m}', f'#define {m} {sa[m]}']
                state[m] = sa[m]
        shared += v.lines[SWSH][f['start']:f['end'] + 1] + ['']
    with open(SHARED, 'w', encoding='utf-8') as out:
        out.write('\n'.join(shared))

    for path, funcs in ((SWSH, fs), (CLASSIC, fc)):
        lines = v.lines[path]
        spans = sorted((funcs[n]['start'], funcs[n]['end']) for n in moved)
        first_def = min(f['start'] for f in v.funcs[path].values())

        def declared(name):
            # column 0 and a return type before the name: a call is indented
            pat = re.compile(r'^[A-Za-z_][^;{=(]*[\s\*]%s\s*\([^;{]*\)\s*;' % re.escape(name))
            return any(pat.match(x) for x in lines)

        protos = [funcs[n]['sig'] + ';' for n in moved
                  if not declared(n) and (funcs[n]['static'] or not header_declares(n))]
        gone = {k for a, b in spans for k in range(a, b + 1)}
        # the blank line after a removed function goes with it
        gone |= {b + 1 for a, b in spans if b + 1 < len(lines) and lines[b + 1].strip() == ''}
        marker = '// Defined in party_menu_shared.inc.c, included at the end of this file.'
        first_run = marker not in lines
        new = []
        for idx, text in enumerate(lines):
            if idx == first_def and protos and first_run:
                new += [marker] + protos + ['']
            if idx not in gone:
                new.append(text)
        if protos and not first_run:
            # the block a first run wrote: add to it, before its blank line
            at = new.index(marker) + 1
            while at < len(new) and new[at].strip() != '':
                at += 1
            new[at:at] = protos
        if INCLUDE_LINE in new:
            with open(path, 'w', encoding='utf-8') as out:
                out.write('\n'.join(new))
            continue
        # the include goes at the end, inside the SwSh file's wrapper #if
        end = len(new)
        while end > 0 and new[end - 1].strip() == '':
            end -= 1
        if path == SWSH and new[end - 1].startswith('#endif'):
            new[end - 1:end - 1] = ['', INCLUDE_LINE]
        else:
            new[end:end] = ['', INCLUDE_LINE]
        with open(path, 'w', encoding='utf-8') as out:
            out.write('\n'.join(new))
    print(f'Moved {len(moved)} functions into {SHARED}.')
    return 0


if __name__ == '__main__':
    arg = sys.argv[1] if len(sys.argv) > 1 else ''
    if arg == '--check':
        sys.exit(check())
    if arg == '--apply':
        sys.exit(apply())
    report()
