#!/bin/bash
# in lane lint: the harness self-tests as scripts/check.sh runs them (its "lint" python lines and "harness self-test" step)
cd /work/cerastes
. build/env.sh
out=build/m4.5e2/s0/pf; rm -rf $out; mkdir -p $out
export CERASTES_REQUIRE_E2E=1
vlibc_dir="$(python3 scripts/vlibc_tree.py resolve)"
i=0
run() {
  i=$((i + 1)); n=$(printf '%02d' $i)
  s=$(date +%s)
  "$@" > $out/$n.log 2>&1; rc=$?
  e=$(date +%s)
  printf '%s\t%s\trc=%s\t%ss\t%s\n' "$n" "$*" $rc $((e - s)) "$(tail -1 $out/$n.log | cut -c1-200)" >> $out/summary.tsv
}
run python3 -m py_compile scripts/*.py
run python3 scripts/run_tests.py --check-headers
run python3 scripts/check_doc_examples.py
run python3 scripts/vlibc_contracts.py check --include-dir "${vlibc_dir#* }/include/vlibc" --list tests/vlibc/trusted_contracts.txt
run python3 scripts/mutate.py --validate
run python3 scripts/test_run_tests.py
run python3 scripts/test_walker_oracle.py
run python3 scripts/test_lint_viper.py
run python3 scripts/test_lint_mutate.py
run python3 scripts/test_lintcmp.py
run python3 scripts/test_mutate.py
run python3 scripts/test_vlibc_contracts.py
run python3 scripts/test_object_identity.py
echo done > $out/DONE
