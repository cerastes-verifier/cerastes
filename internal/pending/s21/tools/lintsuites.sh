#!/usr/bin/env bash
# lintsuites.sh <checkout> <jobs>: the lint's two whole suites (test_lint_viper, test_lint_mutate) from a checkout, once
exec python3 -c "import sys; sys.path.insert(0,'$1/scripts'); import run_selftests as r; r.table_problems=lambda t: []; sys.exit(r.run(r.Table(r.HERE, ('test_lint_viper','test_lint_mutate'), r.SPLIT, r.ALONE), $2))"
