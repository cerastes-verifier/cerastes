#!/usr/bin/env bash
# the stages of scripts/check.sh after the VIR self-test's run, on the same build and output (that stage was red on three Silicon limits)
set -euo pipefail
cd /work/cerastes
export CERASTES_REQUIRE_E2E=1
step() { printf '\n==== %s\n' "$*"; }
step "the three cases again"
python3 scripts/run_tests.py -j 3 build/vir-selftest/bit_xor_chain_eight_range_s32.vpr build/vir-selftest/bit_xor_chain_eight_range_s64.vpr build/vir-selftest/bit_xor_chain_eight_range_s128.vpr
step "vir self-test: the lint"
python3 scripts/lint_viper.py build/vir-selftest/*.vpr
step "token table"
CERASTES_TOKEN_CORPUS=build/vpr:build/vir-selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table
step "walker oracle"
python3 scripts/walker_oracle.py
step "docs"
scripts/build_docs.sh
python3 scripts/check_doc_examples.py --html build/doc
python3 scripts/edg_tree.py describe --verify-build
python3 scripts/vlibc_tree.py describe
printf '\nrest2.sh: the stages after the VIR self-test are green (NOT the full check)\n'
