#!/bin/bash
# run_batteries.sh: the batteries that depend on lint_mutate's count_positions, rerun on the fixed tool (snapshot lint32; lint_viper.py md5 d308c3e8...)
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
. build/m4.5e1e2f/box.env
L=build/m4.5e1e2f/lint-owner/data
R="scripts/box_lane.sh run lint python3 -B scripts/lint_mutate.py --new . --base build/e1e2f-lint-base --jobs 6 --by-kind"
ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al 'cd ~/cerastes-e1e2/lint/build && mkdir -p e1e2f-twotype/regen_neg && cp e1e2f-j1-regen/tests/memory/negative/lint_two_types_* e1e2f-twotype/regen_neg/ && ls e1e2f-twotype/regen_neg/*.vpr | wc -l'
date -u
$R --scope trusted --classes count-restated,loaded-restated --max-per-class 30 --seed 1 --out build/e1e2f-lint-ref/bat1b.tsv build/e1e2f-wit-vir > $L/battery1b.log 2>&1
$R --scope contracts --classes loaded-restated,count-restated --max-per-class 12 --seed 2 --out build/e1e2f-lint-ref/bat2b.tsv build/e1e2f-wit-vir build/e1e2f-wit-regen > $L/battery2b.log 2>&1
for sc in trusted contracts; do
  $R --scope $sc --out build/e1e2f-lint-ref/bat3b.$sc.tsv --expect-refused witness-entry-renamed,witness-type-bogus,witness-ref-bogus,witness-entry-doubled,witness-comment-dropped,witness-added-head build/e1e2f-twotype/vir build/e1e2f-twotype/regen build/e1e2f-twotype/regen_neg > $L/battery3b.$sc.log 2>&1
done
date -u
