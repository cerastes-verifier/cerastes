#!/usr/bin/env bash
# M4.6 session 10: the stages of scripts/check.sh (at 0d353fb0) after "tests", which did not run because the test stage
# failed on one Silicon timeout; copied verbatim from check.sh with part="" pr_base="" long_tier=1 and runs() = yes.
set -euo pipefail
cd /work/cerastes
step() { printf "\n==== %s\n" "$*"; }
runs() { return 0; }
part=""; pr_base=""; long_tier=1
step "rerun of the timed-out test"
python3 scripts/run_tests.py tests/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c
step "viper lint"
# the Viper that the tests above left in build/vpr (invariant 4)
if runs "viper lint"; then
  python3 scripts/lint_viper.py
fi

step "vir self-test"
# VIR's own cases (typing rejections and lowering cases), through Silicon and the lint;
# a directory of its own, emptied first: build/vpr belongs to the harness
# The case count is pinned twice: the tool must state at least VIR_CASES_MIN cases (a smaller
# set must not pass), and the harness must pass exactly the number it stated (a case lost on
# the way, or a file that is not run, must not pass either).
VIR_CASES_MIN=4197
rm -rf build/vir-selftest
mkdir -p build/vir-selftest
vir_out="$(build/cerastes-vir-selftest build/vir-selftest)"
printf '%s\n' "$vir_out"
vir_cases="$(printf '%s\n' "$vir_out" | sed -n 's/^cerastes-vir-selftest: \([0-9][0-9]*\) lowering cases written to .*, 0 problems$/\1/p')"
if [[ ! "$vir_cases" =~ ^[0-9]+$ ]] || (( vir_cases < VIR_CASES_MIN )); then
  echo "check.sh: the VIR self-test stated ${vir_cases:-no number of} cases; at least $VIR_CASES_MIN are expected" >&2
  exit 1
fi
# a part runs its share of the cases (the same harness and lint; the shares partition the cases)
if [[ -z "$part" ]]; then
  python3 scripts/run_tests.py --pr-base="$pr_base" --expect-passed "$vir_cases" build/vir-selftest
  python3 scripts/lint_viper.py build/vir-selftest/*.vpr
else
  python3 scripts/check_parts.py vir "$part" build/vir-selftest "$vir_cases"
fi

step "token table"
# record 0067 item 17: the allow-list of the lint's token-level check is what the regeneration and the VIR self-test write: a token the table lacks
# or an entry nothing uses fails.  The PR tier regenerates only part of build/vpr, so only the full check runs it.
# A part has no corpus of all the tests: the part static regenerates every Viper without Silicon (scripts/regen_vpr.py: byte for
# byte what the tests keep) and reads the table against that and the VIR cases.
if [[ -z "$part" ]]; then
  if [[ -z "$pr_base" ]]; then
    CERASTES_TOKEN_CORPUS=build/vpr:build/vir-selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table
  fi
elif runs "token table"; then
  rm -rf build/vpr-regen
  python3 scripts/regen_vpr.py --out build/vpr-regen
  # the default run's build/vpr has no tests/long (CERASTES_LONG unset: they are skipped), and the regeneration selects them
  # too: leave them out, so that both corpora are the same and a token only the long tier uses fails here as it does there
  rm -rf build/vpr-regen/tests/long
  CERASTES_TOKEN_CORPUS=build/vpr-regen:build/vir-selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table
fi

step "walker oracle"
# every walker golden agrees with an independent print of the IL (--il_display)
if runs "walker oracle"; then
  python3 scripts/walker_oracle.py
fi

step "docs"
if runs docs; then
  scripts/build_docs.sh
  python3 scripts/check_doc_examples.py --html build/doc
fi

python3 scripts/edg_tree.py describe --verify-build
python3 scripts/vlibc_tree.py describe
if [[ -n "$part" ]]; then
  # a part of the PR tier says so: its last line is what gets quoted as evidence
  if [[ -n "$pr_base" ]]; then
    printf '\ncheck.sh: part %s green in the PR tier (not the full check)\n' "$part"
  else
    printf '\ncheck.sh: part %s green (not the full check)\n' "$part"
  fi
  exit 0
fi
if [[ -n "$pr_base" ]]; then
  printf '\ncheck.sh: green in the PR tier (not the full check)\n'
else
  printf '\ncheck-remainder: the stages after the tests: green\n'
fi
if [[ "$long_tier" == 1 ]]; then
  printf 'check.sh: long tier: ran (CERASTES_LONG=1)\n'
else
  printf 'check.sh: long tier: skipped (set CERASTES_LONG=1 to run tests/long)\n'
fi
