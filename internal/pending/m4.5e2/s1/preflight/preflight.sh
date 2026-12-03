#!/usr/bin/env bash
# The preflight of M4.5e2 session 1 (instance 4 of the test-mutator).  Run once; never run again.
set -uo pipefail
cd /work/cerastes
. build/env.sh
LOG=build/m4.5e2-preflight.log
: > "$LOG"
start_all=$SECONDS
results=()
run() {
  local name="$1"; shift
  local t=$SECONDS
  local out
  out="$("$@" 2>&1)"
  local rc=$?
  printf '\n#### %s  (exit %d, %ds)\n$ %s\n' "$name" "$rc" "$((SECONDS - t))" "$*" >> "$LOG"
  printf '%s\n' "$out" | tail -n 12 >> "$LOG"
  printf '%s\n' "$out" > "build/m4.5e2-preflight-full-${name//[^A-Za-z0-9_]/_}.txt"
  results+=("$name: exit $rc ($((SECONDS - t))s)")
}
bashn() { for s in scripts/*.sh; do bash -n "$s" || return 1; done; }
vir_step() {
  rm -rf build/vir-selftest
  mkdir -p build/vir-selftest
  local out
  out="$(build/cerastes-vir-selftest build/vir-selftest)" || { printf '%s\n' "$out"; return 1; }
  printf '%s\n' "$out" | tail -n 3
  local n
  n="$(printf '%s\n' "$out" | sed -n 's/^cerastes-vir-selftest: \([0-9][0-9]*\) lowering cases written to .*, 0 problems$/\1/p')"
  if [[ ! "$n" =~ ^[0-9]+$ ]] || (( n < 3725 )); then
    echo "VIR self-test stated ${n:-no number of} cases; at least 3725 are expected"
    return 1
  fi
  echo "VIR cases: $n (>= 3725)"
}
vlibc_dir="$(python3 scripts/vlibc_tree.py resolve)"

# (a) lint
run a1_bash_n bashn
run a2_shellcheck shellcheck scripts/*.sh
run a3_format scripts/format.sh --check
run a4_py_compile python3 -m py_compile scripts/*.py
run a5_check_headers python3 scripts/run_tests.py --check-headers
run a6_doc_examples python3 scripts/check_doc_examples.py
run a7_vlibc_contracts python3 scripts/vlibc_contracts.py check --include-dir "${vlibc_dir#* }/include/vlibc" --list tests/vlibc/trusted_contracts.txt
run a8_mutate_validate python3 scripts/mutate.py --validate
# (b) edg configuration
run b1_edg_config scripts/check_edg_config.sh
run b2_edg_options scripts/check_edg_options.sh
run b3_vlibc_headers scripts/check_vlibc_headers.sh
# (c) harness self-tests
export CERASTES_REQUIRE_E2E=1
for t in test_run_tests test_walker_oracle test_lint_viper test_lint_mutate test_lintcmp test_mutate test_vlibc_contracts test_object_identity; do
  run "c_$t" python3 "scripts/$t.py"
done
# (d) VIR self-test generation and lint
run d1_vir_generate vir_step
run d2_vir_lint bash -c 'python3 scripts/lint_viper.py build/vir-selftest/*.vpr'
# (e) walker oracle
run e_walker_oracle python3 scripts/walker_oracle.py
# (f) docs
run f1_build_docs scripts/build_docs.sh
run f2_doc_examples_html python3 scripts/check_doc_examples.py --html build/doc
# (g) tree descriptions
run g1_edg_tree python3 scripts/edg_tree.py describe --verify-build
run g2_vlibc_tree python3 scripts/vlibc_tree.py describe

{
  printf '\n==== SUMMARY (total %ds)\n' "$((SECONDS - start_all))"
  printf '%s\n' "${results[@]}"
} >> "$LOG"
tail -n $((${#results[@]} + 3)) "$LOG"
