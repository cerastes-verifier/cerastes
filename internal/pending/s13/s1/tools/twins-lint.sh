#!/usr/bin/env bash
# twins-lint.sh <lint checkout>: the regeneration of the four lane twins (v3's binaries, a checkout with the twins in it) and that checkout's lint over them
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; D=$S/$1; cd "$D" || exit 1
cp "$S"/test-mutator-c/F/tests/memory/negative/own_deep_*.c tests/memory/negative/
# shellcheck disable=SC1091
. build/env.sh; rm -rf "$S/orch/twins"; l=$(cd "$S/test-mutator-c/F" && ls tests/memory/negative/*.c)
# shellcheck disable=SC2086
python3 scripts/regen_vpr.py --out "$S/orch/twins" --cerastes "$S/frozen/v3/cerastes" -j 4 --only $l | tail -n 1
CERASTES_JOBS=1 python3 scripts/lint_viper.py $(find "$S/orch/twins" -name '*.vpr') | tail -n 3 | cut -c1-250
