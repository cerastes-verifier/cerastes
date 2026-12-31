#!/usr/bin/env bash
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# Build, lint and test everything.  Must be green before code reaches main.
# Requires a prior scripts/bootstrap.sh.
#
# CERASTES_CHECK_BASE unset or empty (the default): the full
# check.  CI's pull requests and pushes set it to the commit they are compared with (decision 0016
# item 14): the PR tier, in which both test runs below make Silicon runs only for the tests changed
# since that commit, the doc examples and a fixed sample; the nightly CI run is the full check.
#
# CERASTES_LONG unset or 0 (the default): the long-running tests under tests/long are skipped, counted in the
# test summary, and the last line says so.  CERASTES_LONG=1 runs them (decision 0057); any other value, the
# empty string included, is an error, and so is 1 together with the PR tier, which never runs them.
#
# On Linux the default C++ library is libstdc++, and the stage "second pass" runs the C++ tests that include a C++ library
# header again on libc++ (run_tests.py --stdlib=libc++; decision 0083 item 9), with --long when CERASTES_LONG=1.  On macOS,
# whose library is libc++, the stage runs nothing.
#
# CERASTES_CHECK_PART unset or empty (the default): the whole check, every stage in the order below.  Set to a part
# (static, tests-K-of-N, long or libcxx: scripts/check_parts.py, decision 0016 item 15): the stages of that part only, so that the
# nightly CI run can spread the full check over jobs that each finish inside GitHub's six hours.  The parts together run
# every stage and every test once; the first three stages, the generation of the VIR cases and the two reports at the
# end are in every part.  A part ends with "part ... green (not the full check)", or, in the PR tier,
# "part ... green in the PR tier (not the full check)", never "all green".
# A part may run in the PR tier too (CERASTES_CHECK_PART together with CERASTES_CHECK_BASE: CI's pull requests and pushes,
# question 656): `static`, `tests-K-of-N` and `libcxx`, never `long`; scripts/check_parts.py gives each part's test runs the same
# --pr-base as the unsplit PR tier's, and the parts together make exactly its Silicon runs and run its stages (the token
# table is not one of them).
#
# CERASTES_CHECK_KEEP_GOING unset or 0 (the default): the check stops at the first stage that fails.  1 (decision 0016,
# question 813; any other value, the empty string included, is an error): when the tests stage fails and every failed
# run is the driver's Silicon time limit (run_tests.py's status 75), the later stages run on the same output, then the
# lost tests run alone (-j 1, their Viper in build/check-alone/vpr, so that build/vpr stays what the tests stage left),
# and the check ends with status 1 and a line that starts with "check.sh: NOT green:" and ends with the status of the run
# alone.  Any other failure stops at once.
# CI does not set it.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

step() { printf '\n==== %s\n' "$*"; }

# After every final line, green or not: a check whose time limits were multiplied says so (audit H1, A2).  The value is
# only reported here; run_tests.py refuses a wrong one.
report_time_scale() {
  if [[ -n "${CERASTES_TIME_SCALE:-}" ]]; then
    printf 'check.sh: time scale %s (CERASTES_TIME_SCALE): every time limit of the harness was multiplied by it\n' "$CERASTES_TIME_SCALE"
  fi
}

pr_base="${CERASTES_CHECK_BASE:-}"
if [[ -n "$pr_base" ]]; then
  printf 'check.sh: the PR tier, against %s (decision 0016 item 14)\n' "$pr_base"
fi

long_tier="${CERASTES_LONG-0}"
case "$long_tier" in
  0 | 1) ;;
  *)
    echo "check.sh: CERASTES_LONG=$long_tier is not 0 or 1 (unset it, or set 1 to run tests/long: decision 0057)" >&2
    exit 1
    ;;
esac
if [[ -n "$pr_base" && "$long_tier" == 1 ]]; then
  echo "check.sh: CERASTES_LONG=1 cannot be combined with the PR tier, which never runs tests/long (decision 0057)" >&2
  exit 1
fi
long_flag=""
if [[ "$long_tier" == 1 ]]; then
  long_flag="--long"
fi

keep_going="${CERASTES_CHECK_KEEP_GOING-0}"
case "$keep_going" in
  0 | 1) ;;
  *)
    echo "check.sh: CERASTES_CHECK_KEEP_GOING=$keep_going is not 0 or 1 (unset it, or set 1 to go on after tests lost to the Silicon time limit: decision 0016)" >&2
    exit 1
    ;;
esac
time_limit_report=build/check-time-limits.txt
keep_going_flag=""
if [[ "$keep_going" == 1 ]]; then
  keep_going_flag="--time-limit-report=$time_limit_report"
  rm -f "$time_limit_report"
fi

part="${CERASTES_CHECK_PART:-}"
if [[ -n "$part" ]]; then
  python3 scripts/check_parts.py validate "$part"
  printf 'check.sh: part %s of the check (decision 0016 item 15)\n' "$part"
fi
# runs STAGE: whether this run (the whole check, or its part) runs the stage whose step name is STAGE.  check_parts.py
# answers `yes` or `no` and exits 0; anything else (a crash, a signal, another status, no answer, another word) stops the
# check, so that a failure of the helper can never read as "this part does not run the stage" and skip it.
runs() {
  local answer
  if [[ -z "$part" ]]; then
    return 0
  fi
  answer="$(python3 scripts/check_parts.py runs "$part" "$1")" || {
    echo "check.sh: scripts/check_parts.py runs $part \"$1\" failed; the stage question has no answer" >&2
    exit 1
  }
  case "$answer" in
    yes) return 0 ;;
    no) return 1 ;;
    *)
      echo "check.sh: scripts/check_parts.py runs $part \"$1\" answered \"$answer\", not yes or no" >&2
      exit 1
      ;;
  esac
}

step "edg tree"
python3 scripts/edg_tree.py check

step "vlibc tree"
# decision 0046: third_party/vlibc is clean, at its gitlink, a commit of vlibc's main; an override only off main
python3 scripts/vlibc_tree.py check

step "build"
scripts/bootstrap.sh --build-only

step "lint"
if runs lint; then
  for script in scripts/*.sh; do
    bash -n "$script"
  done
  command -v shellcheck >/dev/null || { echo "check.sh: shellcheck missing; run scripts/bootstrap.sh" >&2; exit 1; }
  shellcheck scripts/*.sh
  # the tool code keeps the owner's Boost style (decision 0051), checked with the pinned clang-format
  scripts/format.sh --check
  python3 -m py_compile scripts/*.py
  # every tracked path, the submodules' too, can be checked out on Windows and on a case-insensitive file system (decision 0068 item 3)
  python3 scripts/check_paths.py
  # the measured part of record 0011's closed list is what the script writes from the committed measurement
  python3 scripts/config_macros_table.py --check
  python3 scripts/run_tests.py --check-headers
  python3 scripts/check_doc_examples.py
  # the contracts vlibc's headers trust are the committed list (decision 0046 item 8): a pin move that changes one
  # fails here until tests/vlibc/trusted_contracts.txt is changed and audited
  vlibc_dir="$(python3 scripts/vlibc_tree.py resolve)"
  python3 scripts/vlibc_contracts.py check --include-dir "${vlibc_dir#* }/include/vlibc" --list tests/vlibc/trusted_contracts.txt
  # the mutants of the must-verify tests generate, and the equivalence list is current
  # (the full mutation run, with the verifier, is an acceptance step)
  python3 scripts/mutate.py --validate
  # the parts of the check are a partition of the tests: every test file is in exactly one (decision 0016 item 15)
  python3 scripts/check_parts.py verify
fi

step "edg configuration"
if runs "edg configuration"; then
  scripts/check_edg_config.sh
  scripts/check_edg_options.sh
  # vlibc's headers compiled as ordinary (non-system) headers with the driver's flags, no diagnostic (decision 0046 item 3)
  scripts/check_vlibc_headers.sh
  # what cerastes sees through vlibc's shim is what g++ and clang see (decision 0083 item 4), over every C++ library; every
  # difference is printed, so that one run shows a platform's whole list
  python3 scripts/shim_fingerprint.py --all
  # the macros behind every standard header of every C++ library are the ones its build defines (decision 0083 item 8)
  python3 scripts/stdlib_macros.py
  # the sizes, values and types of every C++ library are the ones its compilers give (decision 0083 item 7)
  python3 scripts/stdlib_values.py
fi

step "harness self-test"
# The self-tests that need the real front end must fail, not skip, here.
if runs "harness self-test"; then
  export CERASTES_REQUIRE_E2E=1
  # every suite of scripts/test_*.py, cut into units that run at once; a test that does not run, or does not count,
  # fails here (decision 0016 item 16)
  python3 scripts/run_selftests.py
fi

step "tests"
tests_status=0
if [[ -z "$part" ]]; then
  if python3 scripts/run_tests.py --pr-base="$pr_base" ${long_flag:+"$long_flag"} ${keep_going_flag:+"$keep_going_flag"}; then
    tests_status=0
  else
    tests_status=$?
  fi
elif runs tests; then
  if python3 scripts/check_parts.py run-tests "$part" ${keep_going_flag:+"$keep_going_flag"}; then
    tests_status=0
  else
    tests_status=$?
  fi
fi
# status 75 with keep-going: every failed run was lost to the time limit; remembered in tests_status, the later stages run,
# and the check ends red below.  Every other failure stops here with its status.
lost_runs=0
if (( tests_status == 75 )) && [[ "$keep_going" == 1 ]]; then
  if [[ ! -s "$time_limit_report" ]]; then
    echo "check.sh: the tests stage ended with status 75 and $time_limit_report is empty or missing" >&2
    exit 1
  fi
  lost_runs="$(awk 'END { print NR }' "$time_limit_report")"
  printf 'check.sh: %s test run(s) lost to the Silicon time limit in the tests stage; the later stages run all the same, and the check will end red\n' "$lost_runs"
elif (( tests_status != 0 )); then
  exit "$tests_status"
fi

step "second pass"
# Linux only: the C++ tests that include a C++ library header again, on libc++ (decision 0083 item 9); its Viper goes to
# build/libc++/vpr and is not linted.  A part: `libcxx` the tests outside tests/long, `long` those inside it.  Keep-going
# runs it after a lost run of the tests stage too, and writes its lost runs to a report of its own, which is added to the
# tests stage's (the run name ends `, libc++]`, by which the lost test is run again alone with --stdlib=libc++).
pass_report=build/check-time-limits-libcxx.txt
pass_lost=0
if runs "second pass" && [[ "$(uname -s)" == Linux ]]; then
  pass_flag=""
  if [[ "$keep_going" == 1 ]]; then
    pass_flag="--time-limit-report=$pass_report"
    rm -f "$pass_report"
  fi
  pass_status=0
  if [[ -z "$part" ]]; then
    python3 scripts/run_tests.py --stdlib=libc++ --pr-base="$pr_base" ${long_flag:+"$long_flag"} ${pass_flag:+"$pass_flag"} || pass_status=$?
  else
    python3 scripts/check_parts.py second-pass "$part" ${pass_flag:+"$pass_flag"} || pass_status=$?
  fi
  if (( pass_status == 75 )) && [[ "$keep_going" == 1 ]]; then
    if [[ ! -s "$pass_report" ]]; then
      echo "check.sh: the second pass ended with status 75 and $pass_report is empty or missing" >&2
      exit 1
    fi
    pass_lost="$(awk 'END { print NR }' "$pass_report")"
    printf 'check.sh: %s test run(s) lost to the Silicon time limit in the second pass (libc++); the later stages run all the same, and the check will end red\n' "$pass_lost"
    cat "$pass_report" >> "$time_limit_report"
    lost_runs=$((lost_runs + pass_lost))
    tests_status=75
  elif (( pass_status != 0 )); then
    exit "$pass_status"
  fi
fi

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
# The rejection cases are checked inside the tool and leave no file, so the number it states is
# pinned from below too: a dropped rejection case must not pass.
VIR_CASES_MIN=6405
VIR_REJECTIONS_MIN=2078
rm -rf build/vir-selftest
mkdir -p build/vir-selftest
vir_out="$(build/cerastes-vir-selftest build/vir-selftest)"
printf '%s\n' "$vir_out"
vir_cases="$(printf '%s\n' "$vir_out" | sed -n 's/^cerastes-vir-selftest: \([0-9][0-9]*\) lowering cases written to .*, 0 problems$/\1/p')"
if [[ ! "$vir_cases" =~ ^[0-9]+$ ]] || (( vir_cases < VIR_CASES_MIN )); then
  echo "check.sh: the VIR self-test stated ${vir_cases:-no number of} cases; at least $VIR_CASES_MIN are expected" >&2
  exit 1
fi
vir_rejections="$(printf '%s\n' "$vir_out" | sed -n 's/^cerastes-vir-selftest: [0-9][0-9]* lowering cases written to .*, \([1-9][0-9]*\) rejection cases checked, 0 problems$/\1/p')"
if [[ ! "$vir_rejections" =~ ^[0-9]+$ ]] || (( vir_rejections < VIR_REJECTIONS_MIN )); then
  echo "check.sh: the VIR self-test stated ${vir_rejections:-no number of} rejection cases; at least $VIR_REJECTIONS_MIN are expected" >&2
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

step "run-time contracts"
# tests/run_contracts, built with -DCERASTES_RUN_CONTRACTS=1 and =2 by GCC 16 or later and run (decision 0008, "Amended by S17");
# an older GCC, or none, prints a note
if runs "run-time contracts"; then
  python3 scripts/run_contracts.py
fi

step "docs"
if runs docs; then
  scripts/build_docs.sh
  python3 scripts/check_doc_examples.py --html build/doc
fi

python3 scripts/edg_tree.py describe --verify-build
python3 scripts/vlibc_tree.py describe
# Keep-going only: the tests stage lost runs to the time limit and every later stage above was green.  The lost tests run
# alone, after everything that reads build/vpr, and the check ends red whatever they give.
if (( tests_status != 0 )); then
  step "the tests lost to the time limit, alone"
  lost_tests=()
  while IFS= read -r test_file; do
    if [[ -n "$test_file" ]]; then
      lost_tests+=("$test_file")
    fi
  done < <(grep -v ', libc++\]$' "$time_limit_report" | sed 's/ \[[^]]*\]$//' | sort -u)
  # those the second pass lost: run again as the pass ran them, never with the default library
  pass_tests=()
  while IFS= read -r test_file; do
    if [[ -n "$test_file" ]]; then
      pass_tests+=("$test_file")
    fi
  done < <(grep ', libc++\]$' "$time_limit_report" | sed 's/ \[[^]]*\]$//' | sort -u)
  # A list with no test (the report is gone or empty by now) is nothing to run alone: run_tests.py without a path would
  # run the whole tree.
  passed_alone=0
  if (( ${#lost_tests[@]} + ${#pass_tests[@]} == 0 )); then
    alone="nothing was run alone: $time_limit_report names no test"
  else
    alone_status=0
    : > build/check-time-limits-alone.log
    if (( ${#lost_tests[@]} > 0 )); then
      python3 scripts/run_tests.py -j 1 --vpr-dir build/check-alone/vpr "${lost_tests[@]}" | tee build/check-time-limits-alone.log || alone_status=$?
    fi
    if (( ${#pass_tests[@]} > 0 )); then
      python3 scripts/run_tests.py -j 1 --stdlib=libc++ --vpr-dir build/check-alone/vpr "${pass_tests[@]}" | tee -a build/check-time-limits-alone.log || alone_status=$?
    fi
    # a lost run passed alone only when its own PASS line is there
    passed_alone="$(awk 'NR == FNR { lost["PASS  " $0] = 1; next } $0 in lost { n++; delete lost[$0] } END { print n + 0 }' "$time_limit_report" build/check-time-limits-alone.log)"
    alone="the run alone ended with status $alone_status"
  fi
  scope="the check"
  if [[ -n "$part" ]]; then
    scope="part $part"
  fi
  if [[ -n "$pr_base" ]]; then
    scope="$scope in the PR tier"
  fi
  where="the tests stage"
  if (( pass_lost == lost_runs && pass_lost > 0 )); then
    where="the second pass"
  elif (( pass_lost > 0 )); then
    where="the tests stage and the second pass"
  fi
  printf '\ncheck.sh: NOT green: %s: %s test run(s) reached the Silicon time limit in %s, %s passed alone and %s did not; every later stage was green; %s\n' "$scope" "$lost_runs" "$where" "$passed_alone" "$((lost_runs - passed_alone))" "$alone"
  report_time_scale
  if [[ -z "$part" ]]; then
    if [[ "$long_tier" == 1 ]]; then
      printf 'check.sh: long tier: ran (CERASTES_LONG=1)\n'
    else
      printf 'check.sh: long tier: skipped (set CERASTES_LONG=1 to run tests/long)\n'
    fi
  fi
  exit 1
fi
if [[ -n "$part" ]]; then
  # a part of the PR tier says so: its last line is what gets quoted as evidence
  if [[ -n "$pr_base" ]]; then
    printf '\ncheck.sh: part %s green in the PR tier (not the full check)\n' "$part"
  else
    printf '\ncheck.sh: part %s green (not the full check)\n' "$part"
  fi
  report_time_scale
  exit 0
fi
if [[ -n "$pr_base" ]]; then
  printf '\ncheck.sh: green in the PR tier (not the full check)\n'
else
  printf '\ncheck.sh: all green\n'
fi
report_time_scale
if [[ "$long_tier" == 1 ]]; then
  printf 'check.sh: long tier: ran (CERASTES_LONG=1)\n'
else
  printf 'check.sh: long tier: skipped (set CERASTES_LONG=1 to run tests/long)\n'
fi
