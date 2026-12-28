# test-mutator, briefing 1: part T in the harness (the tie, the second pass, goldens per library)

Read: S/briefings/common.md; record /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md items 2 and 9; the plan's section 1
(rows and "New tests owed"), section 3 "Commit 1, part T" (test-mutator's sentences) and section 4; tests/README.md on verify options,
modes and platforms, and goldens. The interface with edg-backend-A: S/briefings/edg-backend-A-2.md, "Build" 2 and 4.
**You own:** scripts/run_tests.py, run_contracts.py, check_parts.py, test_check_parts.py, test_run_tests.py, tests/. Not check.sh yet: it does
not call the second pass before session 2. You add no tie to an existing test in this session (session 2 does).

**Build**
1. `--stdlib=` in VERIFY_OPTIONS_ALLOWED as a pattern: libc++, libstdc++, libstdc++-<N>. A tied test is skipped **by name** (counted, listed)
   on a host whose table has no such row; a tie on a C-only test is a header error.
2. native-ok for a tied test: clang with -stdlib=libc++ or --gcc-install-dir=, GCC only when its major is the tie's. So the rule that a
   positive test carries native-ok stands.
3. The second pass, `run_tests.py --stdlib=libc++`: only the tests whose own text has an `#include <name>` without `.h`; the filter stands
   where the platform skip stands, after the orphan and twin checks; the option goes on every C++ verify and front-end command; tied
   tests never run in it; its Viper goes to a directory of its own under build/, not linted.
4. Goldens by library: <test>.libc++.golden and <test>.libstdc++.golden, else <test>.golden; the orphan rule knows the other
   library's file; --update-golden writes the file of the library it ran.
5. run_contracts.py skips tests tied to libc++. check_parts.py and its self-test know the pass as a part (Linux only), not yet called.
6. test_run_tests.py: rows for each rule above, and the pinned copies of ci-linux.sh's lines after edg-backend-A reports them.
7. New tests, tied: one verified program over <string_view> under --stdlib=libstdc++ (platform: linux) with its must-fail twin. No
   sizeof of a library class (refused until session 3), no version in a tie but where the version is the point.

**Net:** run_selftests.py's classes for what you touched; the harness's default run over tests/scalar gives the same results and the same
command lines as before.
**Your share:** 4 runs with the prover, 8 without. One runner at a time: the il-analyst may still run Step 0's prover, ask by looking at ps.
