#!/usr/bin/env bash
# Cases for ci_needs_build.sh: a wrong "false" here means code merged unbuilt.
cd "$(dirname "$0")" || exit 1
failed=0
check() { # expected, then one changed path per argument
    local want=$1 got
    shift
    got=$(printf '%s\n' "$@" | ./ci_needs_build.sh)
    [ "$got" = "$want" ] || { echo "FAIL: [$*] gave $got, expected $want"; failed=1; }
}
check false README.md
check false docs/plans/x.md .claude/rules/tests.md CHANGELOG.md
check false docs/screenshots/a.png
check true  docs/plus/OPTIONS.md
check true  README.md src/main.c
check true  src/main.c README.md
check true  .github/workflows/build.yml
check true  data/scripts/x.inc
check true  ""
# the last line counts without its newline too
got=$(printf 'README.md\nsrc/main.c' | ./ci_needs_build.sh)
[ "$got" = true ] || { echo "FAIL: unterminated line gave $got"; failed=1; }
[ "$failed" = 0 ] && echo "ci_needs_build.sh: all cases pass"
exit "$failed"
