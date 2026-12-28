#!/usr/bin/env python3
"""Scripts that would wait twice for one special, and so never end.

    python3 tools/check_waitstates.py [root]

Since expansion 1.15.3 the specials marked waitstate=1 in data/specials.inc
wait by themselves. A `waitstate` right after one is ignored by the macro, but
with another command between the two it is a second wait that nothing ends:

    special BattleSetup_StartLegendaryBattle   @ waits for the battle
    playbgm MUS_HG_VS_ARCEUS, 0
    waitstate                                  @ stuck here, controls locked

`callnative <function>` starts the same function without waiting.
"""
import glob
import os
import re
import sys

root = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
with open(os.path.join(root, "data/specials.inc"), encoding="utf-8") as f:
    waiting = set(re.findall(r"def_special (\w+),.*\bwaitstate=1", f.read()))
if not waiting:
    sys.exit("no special with waitstate=1 in data/specials.inc: has the macro changed?")

# What starts a wait of its own, or leaves the script: the waitstate after it
# is not the special's.
STARTS_WAIT = re.compile(r"(special|specialvar|callnative|gotonative|goto|call|return|end|step_end|warp\w*|"
                         r"multichoice\w*|dynmultichoice|dowildbattle|trainerbattle\w*|pokemart\w*|"
                         r"yesnobox|fadescreen\w*|\w+::?)(\s|$)")
problems = 0
for path in sorted(glob.glob(os.path.join(root, "data/**/*.inc"), recursive=True)):
    pending = None
    with open(path, encoding="utf-8") as f:
        for number, line in enumerate(f, 1):
            line = line.split("@")[0].strip()
            if not line:
                continue
            special = re.match(r"(?:special\s+|specialvar\s+\w+\s*,\s*)(\w+)$", line)
            if special:
                pending = (special[1], number) if special[1] in waiting else None
            elif line == "waitstate" and pending:
                print(f"{os.path.relpath(path, root)}:{number}: second wait for {pending[0]} (line {pending[1]}): "
                      "remove this waitstate, or start the function with callnative")
                problems += 1
                pending = None
            elif STARTS_WAIT.match(line) or line == "waitstate":
                pending = None
print(f"{len(waiting)} specials that wait by themselves, {problems} double waits")
sys.exit(problems > 0)
