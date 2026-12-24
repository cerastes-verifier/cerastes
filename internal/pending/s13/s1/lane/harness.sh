#!/usr/bin/env bash
# harness.sh <snapshot name, e.g. v3>: a plain copy of $S/<name>-wt's scripts, tests, doc and include with this lane's twins installed (F/);
# --check-headers over it, then run_tests.py on the four twins with the frozen binaries of that name.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13; S=$W/build/s13/s1; D=$S/test-mutator-c; N=$1
T=$D/v/tree-$N; F=$S/frozen/$N
rm -rf "$T"; mkdir -p "$T/build"
for e in $(ls -A "$S/$N-wt" | grep -vx -e third_party -e build -e .git); do cp -r "$S/$N-wt/$e" "$T/"; done
cp -r "$D/F/tests/." "$T/tests/"
mkdir -p "$T/third_party"; for d in edg silicon vlibc; do ln -s "$W/third_party/$d" "$T/third_party/$d"; done
for d in edg tools; do ln -s "$W/build/$d" "$T/build/$d"; done; for b in cerastes cerastes-fe cerastes-vir-selftest; do ln -s "$F/$b" "$T/build/$b"; done
. "$W/build/env.sh"
export CERASTES_ROOT=$T CERASTES_INCLUDE_DIR=$T/include CERASTES_FE=$F/cerastes-fe CERASTES_VERIFY=$F/cerastes TMPDIR=$D/tmp
python3 -B "$T/scripts/run_tests.py" --check-headers 2>&1 | tail -2
list=$(ls "$D/F/tests/memory/negative/" | sed 's#^#tests/memory/negative/#')
MEM_ONE=20G "$S/tools/memrun" nice -n 10 timeout -k 10 900 python3 -B "$T/scripts/run_tests.py" -v -j 4 $(for f in $list; do echo "$T/$f"; done) 2>&1 | sed "s#$T/##g" | tail -20
