#!/usr/bin/env bash
# il-analyst's sub-step runner.  Usage: . build/m4.5e1e2f/box.env && build/m4.5e1e2f/il-run.sh <ilNN> [<prefix>]
#   Mac compile (through the lock) and format check on my files; snap of src/vir and src/viper; ship to lane il; lane build --fast;
#   the VIR self-test into build/e1e2f-<ilNN> in the lane; the comparison with build/e1e2f-base (maps byte-identical, .vpr identical
#   after the witness comment is stripped); the harness over the cases `<prefix>*`.
set -euo pipefail
W=/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f
cd "$W"
name="$1"
prefix="${2:-}"
. build/env.sh
(cd src && "$CERASTES_CLANG_FORMAT" --dry-run -Werror vir/lower.cpp vir/lowered.h vir/check.cpp viper/emit.cpp viper/selftest.cpp viper/selftest_cases39.inc) && echo "format: clean"
lockf build/m4.5e1e2f/build.lock cmake --build build/cmake > build/m4.5e1e2f/il-compile.log 2>&1 || { tail -30 build/m4.5e1e2f/il-compile.log; exit 1; }
echo "mac compile: ok"
ref="$(build/m4.5e1e2f/box_lane.il.sh snap "e1e2f-$name" "${SNAP_BASE:-HEAD}" -- src/vir src/viper)"
echo "snapshot: $ref $(git rev-parse "$ref")"
build/m4.5e1e2f/box_lane.il.sh ship il "$ref"
build/m4.5e1e2f/box_lane.il.sh build il --fast 2>&1 | tail -3
build/m4.5e1e2f/box_lane.il.sh run il bash -c "git status --short | head -5; rm -rf build/e1e2f-$name && mkdir -p build/e1e2f-$name && build/cerastes-vir-selftest build/e1e2f-$name 2>&1 | tail -30"
