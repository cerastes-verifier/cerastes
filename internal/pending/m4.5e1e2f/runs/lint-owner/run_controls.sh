#!/bin/bash
# run_controls.sh: the same R1 and R2b on report 2's own corpus directories (same paths, so the same seeded samples), lint39
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
. build/m4.5e1e2f/box.env
L=build/m4.5e1e2f/lint-owner/data/B
RUN="scripts/box_lane.sh run lint"
M="$RUN python3 -B scripts/lint_mutate.py --new . --base build/e1e2f-lint-base --jobs 32 --by-kind"
EXP=witness-entry-renamed,witness-type-bogus,witness-ref-bogus,witness-entry-doubled,witness-comment-dropped,witness-added-head
echo "=== R1c $(date -u +%H:%M:%S)"
$M --scope trusted --max-per-class 30 --seed 1 --out build/e1e2f-lint-ref/Cbat1.tsv --expect-refused $EXP build/e1e2f-wit-vir > $L/R1c.log 2>&1
echo "=== R2c $(date -u +%H:%M:%S)"
$M --scope contracts --classes loaded-restated,count-restated --max-per-class 12 --seed 2 --out build/e1e2f-lint-ref/Cbat2b.tsv build/e1e2f-wit-vir build/e1e2f-wit-regen > $L/R2c.log 2>&1
echo "=== done $(date -u +%H:%M:%S)"
