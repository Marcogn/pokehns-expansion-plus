#!/usr/bin/env bash
# Reads changed paths on stdin, one per line. Prints "false" when all of them
# are documentation, so CI can skip the build and the tests; "true" otherwise,
# and when the list is empty (nothing known: build).
#
# docs/plus/OPTIONS.md is documentation CI checks against the code, so it counts.
code=false
seen=false
while IFS= read -r path || [ -n "$path" ]; do
    [ -n "$path" ] || continue
    seen=true
    case "$path" in
        docs/plus/OPTIONS.md) code=true ;;
        *.md | docs/* | .claude/*) ;;
        *) code=true ;;
    esac
done
[ "$seen" = true ] || code=true
echo "$code"
