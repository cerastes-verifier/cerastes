#!/bin/bash
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
. build/m4.5e1e2f/box.env
L=build/m4.5e1e2f/lint-owner/data/LW; mkdir -p $L
RUN="scripts/box_lane.sh run lint"
echo "=== lintcmp base vs new $(date -u +%T)"
$RUN python3 -B scripts/lintcmp.py --base build/e1e2f-lint-base --new . --jobs 32 --out build/e1e2f-lint-ref/LWa build/e1e2f-j2-regen build/e1e2f-j2-vir build/e1e2f-lw-probes build/e1e2f-lw-shapes > $L/lintcmp_base.log 2>&1
echo "=== lintcmp lint39 vs new $(date -u +%T)"
$RUN python3 -B scripts/lintcmp.py --base build/e1e2f-lint39 --new . --jobs 32 --out build/e1e2f-lint-ref/LWb build/e1e2f-j2-regen build/e1e2f-j2-vir build/e1e2f-lw-probes build/e1e2f-lw-shapes > $L/lintcmp_39.log 2>&1
echo "=== selftests $(date -u +%T)"
$RUN bash -c 'for t in test_lint_viper test_lint_mutate test_lintcmp; do echo "== $t"; python3 -B scripts/$t.py 2>&1 | tail -4; done' > $L/selftests.log 2>&1
echo "=== done $(date -u +%T)"
