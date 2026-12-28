# test-mutator, briefing 2 (a fresh instance): the tests of question 2129, then part P's permanent check and tests

Read: S/briefings/common.md; S/test-mutator-state.md and S/test-mutator-report-1.md (your predecessor's: part T in the harness is done, its files are in
W, uncommitted, and are being committed as Commit 1: do not change scripts/run_tests.py, run_contracts.py, check_parts.py before I say it has landed);
record /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0011-verify-driver.md, the last section (question 2129's rule, with 2138); record 0083 item 4 and "Tests".
**You own:** tests/, scripts/test_run_tests.py (new classes; no existing expected value), scripts/shim_fingerprint.py and its self-test (new files),
scripts/check.sh (one line for the new check).

**Job 1, question 2129** (first; small). The builder's report: S/edg-backend-A-report-3.md, "Tests for test-mutator" (nine items) and its
"Addition" (coming: the exemption of 2138 has rows too). A class in scripts/test_run_tests.py beside SystemIncludeRouteTests, with the regeneration hook, both
modes; STDIN_ONLY_TAGS gets the tag with the class named. Driver for it: S/frozen/q2129/ (ready when its README is there). Mutants: with the check taken
out, with "same bytes" always true, and with the exemption taken wider than vlibc's directories, at least one test must fail each (the builder can
give you such binaries, or build them in your own scratch).

**Job 2, part P's check: scripts/shim_fingerprint.py** as record 0083 item 4 says ("The property, kept by a check"): (i) the fingerprint of overloads and
guards (the planning's tool: internal/pending/cxx-library/planning/tools/fp/run.py, 13 forms, seven bits; the advisor's: S/advisor/p8, 15 forms, nine bits);
(ii) every macro, reserved names included, of the front end with vlibc's directories against the front end without them (--list_macros; see
S/edg-backend-A/macros/ for how it was measured); (iii) the public macros of the front end against clang and g++, both directions. C23 and C++20, over every row
of CERASTES_CXX_LIBRARIES. Forms: each header alone and in pairs; a later <stddef.h>; each guard of vlibc defined first; the pass-through macro
defined first; each platform guard defined first (glibc's _STDLIB_H, _STRING_H) **and each of the C++ library's own guards defined first
(_GLIBCXX_CSTDLIB, _LIBCPP_CSTDLIB and those of the other headers in the forms): edg-backend-B showed that the forwarder as filed fails there;** the rule's
text for that is being decided, so write the forms and let them be red until the vlibc side is final.
The allowed differences are a table in the script, each with its reason; a listed difference that no longer occurs is red. Compilers: those build/env.sh
names, g++ only over the row of its own major. Fast: in check.sh's static stage, a minute or two with 8 workers. A self-test, scripts/test_shim_fingerprint.py:
a faulty shim of each kind that was found so far (the planning's plain forwarder; the guard before the include_next; the whole <stddef.h>; the
unconditional #undef; the record's first text) must be red.
**Job 3, part P's tests** (the plan's section 3, "Commit 2, part P", and the record's "Tests", item 4), as files under tests/vlibc/ tied where the plan
says so, each with its twin; question 2120: tests/vlibc/negative/reject_guard_defined_before_stdlib.c becomes `// c-only:` with the reason, its expect: line
as it is (the owner's word). New vlibc: /home/matt/Documents/cerastes/vlibc-cstdlib (CERASTES_VLIBC_SRC); its driver and self-check are edg-backend-B's
(S/edg-backend-B/bin/).
**Your share:** 8 front-end workers, 3 runs with the prover. Counsel: two calls.
Report after job 1 (S/test-mutator-report-2.md), then after jobs 2 and 3 (-3.md).
