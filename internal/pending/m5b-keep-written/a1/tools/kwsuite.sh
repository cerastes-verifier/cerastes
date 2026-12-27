#!/usr/bin/env bash
# usage: kwsuite.sh <label> <commit> <jobs> <filters> [extra edgy args]   -- ON THE OLD COMPUTER, in the lane
# ~/cerastes-lanes/keep-written (copied from internal/pending/m5b/s3/tools/run.sh): EDG's harness in EDG's pinned dev-env
# image, preset linux-gcc-debug, configurations edg_x86_64 and edg_x86_64_cp, clean build; tree = the lane's clone.
# Results in runs/<label>/ (run.log, commit.txt, results/, cmp.txt = differences from the commit's own expectations).
set -u
LABEL=$1; COMMIT=$2; JOBS=$3; FILTERS=$4; shift 4; EXTRA="$*"
L=$HOME/cerastes-lanes/keep-written
OUT=$L/runs/$LABEL
mkdir -p "$OUT"; rm -f "$OUT/done"
exec > "$OUT/run.log" 2>&1
cd "$L/tree" || exit 1
export PATH=$L/shim:$PWD/dev_tools/bin:$PATH PYTHONPATH=$PWD/dev_tools/pylibs
export CERASTES_EDG_JOB=kw-$LABEL
date -u
git checkout -q --detach "$COMMIT" || { echo "CHECKOUT FAILED" > "$OUT/result.txt"; touch "$OUT/done"; exit 1; }
git rev-parse HEAD > "$OUT/commit.txt"
PRESET=linux-gcc-debug; BDIR=build/gcc; BASE=bases/docker/dev-env/gcc; CONFIGS=edg_x86_64,edg_x86_64_cp
rm -rf $BDIR
export EDG_DOCKER_HOST_PATHS=1 EDG_BASE=$PWD/$BASE
edg-exec -- cmake --preset $PRESET || { echo "CONFIGURE FAILED" > "$OUT/result.txt"; touch "$OUT/done"; exit 1; }
edg-exec -- cmake --build $BDIR -j "$JOBS" || { echo "BUILD FAILED" > "$OUT/result.txt"; touch "$OUT/done"; exit 1; }
date -u
T=.tmp/run-$LABEL; rm -rf "$T"; mkdir -p "$T"
echo "export EDG_BASE=\"/edg/workspace/$BASE\"" > "$T/build-0.sh"
: > "$T/edgy.edgivk"
for c in ${CONFIGS//,/ }; do
  echo "prefix_source TEST_$c $BDIR/environment.sh" >> "$T/edgy.edgivk"
  echo "prefix_source TEST_$c $T/build-0.sh" >> "$T/edgy.edgivk"
done
TS=$(date +%Y.%m.%d-%H.%M.%S)
echo "exec edgy --run-timestamp=$TS --config=\"$CONFIGS\" -j $JOBS $EXTRA $FILTERS" >> "$T/edgy.edgivk"
cat "$T/edgy.edgivk"
edg-exec -- "edg-prefix-env-loader $T/edgy.edgivk | cat"
echo $? > "$OUT/edgy.exit"
echo "$TS" > "$OUT/run_timestamp.txt"
rm -rf "$OUT/results"; cp -r "tests/runs/$TS" "$OUT/results" 2>/dev/null || true
# shellcheck disable=SC2086  # the suites are words
for c in ${CONFIGS//,/ }; do python3 "$L/cmp_run.py" "$L/tree" "$TS" "$c" "$(cat "$OUT/commit.txt")" ${FILTERS//,/ }; done > "$OUT/cmp.txt" 2>&1
date -u
touch "$OUT/done"
