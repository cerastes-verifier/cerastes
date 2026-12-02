#!/bin/bash
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
. build/m4.5e1e2f/box.env
L=build/m4.5e1e2f/lint-owner/data/A; mkdir -p $L
RUN="scripts/box_lane.sh run lint"
echo "=== selftests $(date -u +%T)"
$RUN bash -c 'for t in test_lint_viper test_lint_mutate test_lintcmp; do echo "== $t"; python3 -B scripts/$t.py 2>&1 | tail -4; done' > $L/selftests.log 2>&1
echo "=== lintcmp base vs new $(date -u +%T)"
$RUN python3 -B scripts/lintcmp.py --base build/e1e2f-lint-base --new . --jobs 32 --out build/e1e2f-lint-ref/A3 build/e1e2f-j2-regen build/e1e2f-j2-vir build/e1e2f-lw-probes build/e1e2f-lw-shapes build/e1e2f-lw2-probes > $L/lintcmp_base.log 2>&1
echo "=== lintcmp lint42 vs new $(date -u +%T)"
$RUN python3 -B scripts/lintcmp.py --base build/e1e2f-lw3/old42 --new . --jobs 32 --out build/e1e2f-lint-ref/A3b build/e1e2f-j2-regen build/e1e2f-j2-vir build/e1e2f-lw-probes build/e1e2f-lw-shapes build/e1e2f-lw2-probes > $L/lintcmp_42.log 2>&1
echo "=== done $(date -u +%T)"
