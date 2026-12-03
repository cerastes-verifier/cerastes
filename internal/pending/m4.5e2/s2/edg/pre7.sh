#!/usr/bin/env bash
# Task 7 step 5 (run inside the lane's container, in /work/cerastes)
. build/env.sh
run() { local n="$1"; shift; echo "=== $n: $*"; "$@" > "build/e2s2-x21/pre-$n.log" 2>&1; local rc=$?; echo "rc=$rc"; tail -4 "build/e2s2-x21/pre-$n.log"; }
run lint-regen python3 scripts/lint_viper.py build/e2s2-x21/regen
run lint-vir bash -c "python3 scripts/lint_viper.py build/e2s2-x21/vir/*.vpr"
run format scripts/format.sh --check
run pycompile python3 -m py_compile scripts/*.py
run shellcheck shellcheck scripts/*.sh
run headers python3 scripts/run_tests.py --check-headers
run mutate python3 scripts/mutate.py --validate
run docex python3 scripts/check_doc_examples.py
run oracle python3 scripts/walker_oracle.py
run edgtree python3 scripts/edg_tree.py check
run vlibctree python3 scripts/vlibc_tree.py check
