#!/bin/bash
# run_phaseB.sh: phase B proofs on lint39 (lint_viper.py md5 bd13cec9...) over j2's outputs, one run at a time, window table (32 jobs)
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
. build/m4.5e1e2f/box.env
L=build/m4.5e1e2f/lint-owner/data/B
mkdir -p $L
RUN="scripts/box_lane.sh run lint"
J=32
step() { echo "=== $1 $(date -u +%H:%M:%S)"; }
step sets
$RUN bash -c '
cd build
rm -rf e1e2f-j2sets && mkdir -p e1e2f-j2sets/wit-vir e1e2f-j2sets/wit-regen e1e2f-j2sets/twotype/vir e1e2f-j2sets/twotype/regen e1e2f-j2sets/twotype/regen_neg
for f in $(grep -l "cerastes:struct-types" -r e1e2f-j2-vir --include=*.vpr); do cp $f $f.map e1e2f-j2sets/wit-vir/; done
(cd e1e2f-j2-regen && for f in $(grep -l "cerastes:struct-types" -r . --include=*.vpr); do cp --parents $f $f.map ../e1e2f-j2sets/wit-regen/; done)
for f in e1e2w_declared_ranges e1e2w_declared_ranges_reversed e1e2w_defined_two_formals e1e2w_defined_two_formals_swapped e1e2w_defined_two_formals_wrong_claim_fail e1e2w_globals_mixed e1e2w_no_entry_pointer_to_pointer e1e2w_result_and_formal e1e2w_static_local_and_global e1e2w_two_globals_a_then_b e1e2w_two_globals_b_then_a e1e2w_two_globals_wrong_value_fail; do cp e1e2f-j2-vir/$f.vpr e1e2f-j2-vir/$f.vpr.map e1e2f-j2sets/twotype/vir/; done
cp e1e2f-j2-regen/tests/memory/lint_two_types_* e1e2f-j2sets/twotype/regen/
cp e1e2f-j2-regen/tests/memory/negative/lint_two_types_* e1e2f-j2sets/twotype/regen_neg/
for d in wit-vir wit-regen twotype/vir twotype/regen twotype/regen_neg; do echo $d $(find e1e2f-j2sets/$d -name "*.vpr" | wc -l); done
'
step lintcmp-j2
$RUN python3 -B scripts/lintcmp.py --base build/e1e2f-lint-base --new . --jobs $J --out build/e1e2f-lint-ref/Bj2 build/e1e2f-j2-regen build/e1e2f-j2-vir > $L/lintcmp_j2.log 2>&1
step lintcmp-stale
$RUN python3 -B scripts/lintcmp.py --base build/e1e2f-lint-base --new . --jobs $J --out build/e1e2f-lint-ref/Bstale \
  build/e1e2f-base/regen build/e1e2f-base/vir build/e1e2e-lintcorpus/E1 build/e1e2e-lintcorpus/E2a build/e1e2e-lintcorpus/E3a build/e1e2e-lintcorpus/E3b build/e1e2e-lintcorpus/S4 build/e1e2e-lintcorpus/S5 \
  build/audit-L3 build/audit-C4 build/audit-A1 build/audit-A2 > $L/lintcmp_stale.log 2>&1
step plain-lint-j2
$RUN python3 -B scripts/lintcmp.py --base . --jobs $J --out build/e1e2f-lint-ref/Bplain build/e1e2f-j2-regen build/e1e2f-j2-vir > $L/plain_j2.log 2>&1
M="$RUN python3 -B scripts/lint_mutate.py --new . --base build/e1e2f-lint-base --jobs $J --by-kind"
EXP=witness-entry-renamed,witness-type-bogus,witness-ref-bogus,witness-entry-doubled,witness-comment-dropped,witness-added-head
step R1
$M --scope trusted --max-per-class 30 --seed 1 --out build/e1e2f-lint-ref/Bbat1.tsv --expect-refused $EXP build/e1e2f-j2sets/wit-vir > $L/R1.log 2>&1
step R2b
$M --scope contracts --classes loaded-restated,count-restated --max-per-class 12 --seed 2 --out build/e1e2f-lint-ref/Bbat2b.tsv build/e1e2f-j2sets/wit-vir build/e1e2f-j2sets/wit-regen > $L/R2b.log 2>&1
step R3b
for sc in trusted contracts; do
  $M --scope $sc --out build/e1e2f-lint-ref/Bbat3b.$sc.tsv --expect-refused $EXP build/e1e2f-j2sets/twotype/vir build/e1e2f-j2sets/twotype/regen build/e1e2f-j2sets/twotype/regen_neg > $L/R3b.$sc.log 2>&1
done
step selftests
$RUN bash -c 'for t in test_lint_viper test_lint_mutate test_lintcmp; do echo "== $t"; python3 -B scripts/$t.py 2>&1 | tail -4; done' > $L/selftests.log 2>&1
step done
