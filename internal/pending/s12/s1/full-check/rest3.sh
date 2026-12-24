#!/usr/bin/env bash
# rest3.sh: the stages of scripts/check.sh after "tests", on the same build of the same commit (that stage was red on one Silicon limit).
# build/vpr was replaced by the rerun of the one test, so the lint and the token table read a regeneration, as check.sh's part `static` does
# (scripts/regen_vpr.py: byte for byte what the tests keep), tests/long included because the check ran the long tier.
set -euo pipefail
cd /work/cerastes
export CERASTES_REQUIRE_E2E=1
. build/env.sh
step() { printf '\n==== %s (%s)\n' "$*" "$(date -u +%T)"; }
[[ $(git rev-parse HEAD) == 2107d8544d029ce3740bb5821d843077be09f28f && -z $(git status --porcelain --untracked-files=no) ]] || { echo "not the clean commit under check"; exit 9; }
O=build/s12/rest; rm -rf $O build/vpr-regen build/vir-selftest; mkdir -p $O build/vir-selftest

viper() (
  set -euo pipefail
  step "regeneration"; python3 scripts/regen_vpr.py --out build/vpr-regen -j 24
  step "viper lint"; python3 scripts/lint_viper.py build/vpr-regen
)
vir() (
  set -euo pipefail
  step "vir self-test"
  out="$(build/cerastes-vir-selftest build/vir-selftest)"; printf '%s\n' "$out"
  n="$(printf '%s\n' "$out" | sed -n 's/^cerastes-vir-selftest: \([0-9][0-9]*\) lowering cases written to .*, 0 problems$/\1/p')"
  [[ $n =~ ^[0-9]+$ ]] && (( n >= 5182 )) || { echo "only ${n:-no} cases"; exit 1; }
  python3 scripts/run_tests.py --expect-passed "$n" build/vir-selftest
  step "vir self-test: the lint"; python3 scripts/lint_viper.py build/vir-selftest/*.vpr
)
viper > $O/viper.log 2>&1 & a=$!
vir > $O/vir.log 2>&1 & b=$!
ra=0; rb=0; wait $a || ra=$?; wait $b || rb=$?
echo "viper lint rc=$ra"; tail -2 $O/viper.log; echo "vir self-test rc=$rb"; tail -4 $O/vir.log
(( ra == 0 && rb == 0 )) || exit 1
step "token table"
CERASTES_TOKEN_CORPUS=build/vpr-regen:build/vir-selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table
step "walker oracle"
python3 scripts/walker_oracle.py
step "docs"
scripts/build_docs.sh
python3 scripts/check_doc_examples.py --html build/doc
python3 scripts/edg_tree.py describe --verify-build
python3 scripts/vlibc_tree.py describe
printf '\nrest3.sh: every stage after the tests is green (NOT the full check by itself)\n'
