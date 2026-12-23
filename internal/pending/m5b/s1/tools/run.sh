#!/bin/bash
# usage: run.sh <label> <commit> <bits:64|32> <jobs> <filters> [extra edgy args]
# Cerastes EDG suite runner for clang4 (tree ~/cerastes-m5b/edg-suites/tree). Clean build every run.
set -u
LABEL=$1; COMMIT=$2; BITS=$3; JOBS=$4; FILTERS=$5; shift 5; EXTRA="$*"
ROOT=$HOME/cerastes-m5b/edg-suites
OUT=$ROOT/runs/$LABEL
mkdir -p "$OUT"; rm -f "$OUT/done"
exec > "$OUT/run.log" 2>&1
cd $ROOT/tree
export PATH=$ROOT/shim:$PWD/dev_tools/bin:$PATH PYTHONPATH=$PWD/dev_tools/pylibs
export CERASTES_EDG_JOB=m5b-$LABEL
git checkout -q --detach "$COMMIT" || { echo "CHECKOUT FAILED" > $OUT/result.txt; touch $OUT/done; exit 1; }
git rev-parse HEAD > $OUT/commit.txt
if [ "$BITS" = 64 ]; then
  PRESET=linux-gcc-debug; BDIR=build/gcc; BASE=bases/docker/dev-env/gcc; CONFIGS=edg_x86_64,edg_x86_64_cp
else
  PRESET=linux-i686-gcc-debug; BDIR=build/gcc-i686; BASE=bases/docker/dev-env/gcc-i686; CONFIGS=edg_x86_32,edg_x86_32_cp
fi
rm -rf $BDIR
export EDG_DOCKER_HOST_PATHS=1 EDG_BASE=$PWD/$BASE
edg-exec -- cmake --preset $PRESET || { echo "CONFIGURE FAILED" > $OUT/result.txt; touch $OUT/done; exit 1; }
edg-exec -- cmake --build $BDIR -j $JOBS || { echo "BUILD FAILED" > $OUT/result.txt; touch $OUT/done; exit 1; }
T=.tmp/run-$LABEL; rm -rf $T; mkdir -p $T
echo "export EDG_BASE=\"/edg/workspace/$BASE\"" > $T/build-0.sh
: > $T/edgy.edgivk
for c in ${CONFIGS//,/ }; do
  echo "prefix_source TEST_$c $BDIR/environment.sh" >> $T/edgy.edgivk
  echo "prefix_source TEST_$c $T/build-0.sh" >> $T/edgy.edgivk
done
TS=$(date +%Y.%m.%d-%H.%M.%S)
echo "exec edgy --run-timestamp=$TS --config=\"$CONFIGS\" -j $JOBS $EXTRA $FILTERS" >> $T/edgy.edgivk
cat $T/edgy.edgivk
edg-exec -- "edg-prefix-env-loader $T/edgy.edgivk | cat"
echo $? > $OUT/edgy.exit
echo "$TS" > $OUT/run_timestamp.txt
cp -r tests/runs/$TS $OUT/results 2>/dev/null || true
{ echo "edgy exit $(cat $OUT/edgy.exit)"; for c in ${CONFIGS//,/ }; do echo "== $c"; ls tests/runs/$TS/$c/ 2>/dev/null | head -20; done; } > $OUT/result.txt
touch $OUT/done
