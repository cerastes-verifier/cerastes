#!/usr/bin/env bash
# checkb.sh <commit>: Commit B's own checks on the landing worktree, those that do not depend on each other side by side; one line a check.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4; D=$S/land-wt; L=$S/orch/checkb; mkdir -p "$L"
JOBS=${JOBS:-14} "$S/tools/landwt.sh" "$1" > "$L/build.log" 2>&1 || { echo "build failed"; tail -5 "$L/build.log"; exit 1; }
export D S L; . "$D/build/env.sh"
T='tests/annotations/build_check_*.cpp tests/annotations/negative/build_check_*.cpp doc/modules/ROOT/examples/verifying/built_with.cpp doc/modules/ROOT/examples/verifying/library_size.cpp tests/scalar/compiler_gxx_library.cpp tests/scalar/negative/compiler_debug_refused.cpp'
export T
one() { local n=${1%%|*} c=${1#*|} s=$(date +%s); (cd "$D" && bash -c "$c") > "$L/$n.log" 2>&1; local rc=$?; echo "$n rc=$rc $(( $(date +%s)-s )) s: $(tail -1 "$L/$n.log" | cut -c1-150)"; }
export -f one
printf '%s\0' \
  'static|"$S"/tools/static.sh "$D" 4; ! grep -q "rc=[1-9]" "$L"/static.log' \
  'driver|build/cerastes --selftest' \
  'vir|mkdir -p "$L"/vir && build/cerastes-vir-selftest "$L"/vir' \
  'fingerprint|python3 scripts/shim_fingerprint.py --all' \
  'values|CERASTES_JOBS=6 python3 scripts/stdlib_values.py' \
  'compiler|python3 scripts/test_compiler_option.py' \
  'buildcheck|python3 scripts/test_build_check.py' \
  'contracts|python3 scripts/test_run_contracts.py' \
  'tests|flock -w 600 "$S"/runner.lock env MEM_ONE=16G "$S"/tools/memrun python3 scripts/run_tests.py -j 2 $T && flock -w 600 "$S"/runner.lock env MEM_ONE=16G "$S"/tools/memrun python3 scripts/run_tests.py -j 2 --stdlib=libc++ $T tests/scalar/empty_braces_that_hide_no_type.cpp' \
  | xargs -0 -P 8 -I{} bash -c 'one "$1"' _ {}
# the pool uses build/ too: alone, behind the others
[ "${POOL:-0}" = 0 ] || one 'pool|env MEM_ONE=16G "$S"/tools/memrun python3 scripts/run_selftests.py --jobs '"$POOL"
git -C "$D" status --porcelain --untracked-files=no --ignore-submodules=all
