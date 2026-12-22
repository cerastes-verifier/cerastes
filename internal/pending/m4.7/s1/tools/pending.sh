#!/usr/bin/env bash
# pending.sh: copy the session's evidence into internal/pending/m4.7/s1 (idempotent; run again before the close).
set -euo pipefail
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
S=build/m4.7/s1; D=internal/pending/m4.7/s1
mkdir -p $D/{p94,s62/src-a,s62/src-c,s62/fixtures,briefings,edg-fork,orch,test-mutator,tools}
cp $S/*report*.md $D/
cp $S/briefings/*.md $D/briefings/
cp $S/*-state.md $D/
cp $S/record-open-points.md $S/orchestrator-state.md $D/
cp $S/p94/*.{c,cpp,py,types,out,short,exprs} $D/p94/ 2>/dev/null || true
cp $S/s62/a/*.c $S/s62/a/*.py $D/s62/src-a/
cp $S/s62/c/*.c $D/s62/src-c/
cp $S/s62/*.py $S/s62/*.sh $S/s62/fixtures*.txt $D/s62/
cp $S/s62/fixtures/*.vpr $D/s62/fixtures/
cp $S/edg-fork/*.{c,cpp,py} $D/edg-fork/
cp $S/orch/*.c $D/orch/
cp $S/test-mutator/*.py $S/test-mutator/*DONE $D/test-mutator/ 2>/dev/null || true
rm -rf $D/part-a-tests; cp -r $S/part-a-tests $D/part-a-tests
cp $S/tools/{cut.sh,cut2.sh,land.sh,wrap_run_tests.py,wrap_selftest.py,reflow.py,pending.sh} $D/tools/
[ -f $S/edg-backend/baseline.sh ] && cp $S/edg-backend/baseline.sh $D/tools/
[ -f $S/edg-backend-box/lane.sh ] && cp $S/edg-backend-box/lane.sh $D/tools/
cp $S/box-full-check.log.gz $D/
cp $S/tools/final.py $D/tools/
du -sh $D; find $D -type f | wc -l
