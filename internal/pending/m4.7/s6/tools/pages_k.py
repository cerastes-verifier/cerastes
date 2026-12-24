"""pages_k.py <1|2>: the texts of Commits K1 and K2"""
import sys
from pg import edit, P
if sys.argv[1] == '1':
    edit('CLAUDE.md', [("- Harness self-test: python3 scripts/test_run_tests.py\n",
"- Script self-tests: python3 scripts/run_selftests.py   (every scripts/test_*.py suite in a pool, --jobs N or CERASTES_JOBS; --serial;\n  it rebuilds build/, so no other build beside it; one suite or class: python3 scripts/test_run_tests.py [Class])\n")])
    edit(P + 'dev/testing.adoc', [
("python3 scripts/test_run_tests.py               # the harness's own self-test\n",
 "python3 scripts/test_run_tests.py               # the harness's own self-test\npython3 scripts/run_selftests.py                # every script's self-test, in parallel\n"),
(". runs the self-tests of the harness, the lint and its two proving tools (`lint_mutate.py`, `lintcmp.py`), the mutation tool, the contract checker, the object-identity tool and the path check;",
 ". runs the self-tests of the scripts, every `scripts/test_*.py` suite, cut into units that run at once (`scripts/run_selftests.py`): the\n  harness, the lint and its two proving tools (`lint_mutate.py`, `lintcmp.py`), the mutation tools, the contract checker, the object-identity\n  tool, the path check and the runner itself. A test that is listed and does not run makes the stage red;")])
else:
    edit(P + 'dev/testing.adoc', [
("`scripts/test_lint_viper.py` tests the lint.\n",
 "`scripts/test_lint_viper.py` tests the lint. It reads the files in a pool of processes (`--jobs`, else `CERASTES_JOBS`, else half the\nCPUs) and prints what one process would print; a file whose result does not arrive is an error, never a clean file.\n")])
