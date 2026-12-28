#!/usr/bin/env bash
# stages.sh: the static stages of check.sh, each on its own, going on after a red one (inside the container, after a build).
# Order: the shim fingerprint first, the self-tests last (they rebuild build/).  Results: build/cxxlib-stages/summary.
set -u
cd /work/cerastes || exit 1
O=build/cxxlib-stages
rm -rf "$O"
mkdir -p "$O"
export CERASTES_JOBS=24 PYTHONUNBUFFERED=1
run() {
    local name=$1 start=$SECONDS s=0
    shift
    ( set -euo pipefail; "$@" ) > "$O/$name.log" 2>&1 || s=$?
    printf '%s %s status %s, %s s\n' "$(date -u +%T)" "$name" "$s" "$((SECONDS - start))" >> "$O/summary"
}
# `run` calls a function in a subshell of its own, so a failing command inside it ends that stage
shellcheck_all() { for s in scripts/*.sh; do bash -n "$s"; done; shellcheck scripts/*.sh; }
contracts_list() {
    local dir
    dir="$(python3 scripts/vlibc_tree.py resolve)"
    python3 scripts/vlibc_contracts.py check --include-dir "${dir#* }/include/vlibc" --list tests/vlibc/trusted_contracts.txt
}
docs() { scripts/build_docs.sh && python3 scripts/check_doc_examples.py --html build/doc; }
token_table() {
    rm -rf build/vir-selftest build/vpr-regen
    mkdir -p build/vir-selftest
    build/cerastes-vir-selftest build/vir-selftest
    python3 scripts/regen_vpr.py --out build/vpr-regen
    rm -rf build/vpr-regen/tests/long
    CERASTES_TOKEN_CORPUS=build/vpr-regen:build/vir-selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table
}
selftests() { CERASTES_REQUIRE_E2E=1 python3 scripts/run_selftests.py; }
run shim-fingerprint python3 scripts/shim_fingerprint.py --all
run shellcheck shellcheck_all
run format scripts/format.sh --check
run py-compile python3 -m py_compile scripts/*.py
run check-paths python3 scripts/check_paths.py
run check-headers python3 scripts/run_tests.py --check-headers
run doc-examples python3 scripts/check_doc_examples.py
run trusted-contracts contracts_list
run mutate-validate python3 scripts/mutate.py --validate
run parts-verify python3 scripts/check_parts.py verify
run edg-config scripts/check_edg_config.sh
run edg-options scripts/check_edg_options.sh
run vlibc-headers scripts/check_vlibc_headers.sh
run walker-oracle python3 scripts/walker_oracle.py
run run-contracts python3 scripts/run_contracts.py
run docs docs
run token-table token_table
run harness-self-test selftests
echo "$(date -u +%T) end" >> "$O/summary"
