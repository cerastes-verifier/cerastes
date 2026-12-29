# The joined tree of cxx-library and m5b-keep-written: measure and test (an edg-backend instance, "check"; first S/briefings/common.md)
You run tests on one frozen commit and change nothing. Machine: clang4, container `cxxlib-s2`, a tree of your own /work/join; recipe and pitfalls: S/briefings/check-c1.md, S/check-c1-report.md, S/edg-pin/commands.md. Input: a hash and ref from "main". EDG is at the NEW pin 9613577df0 (in third_party/edg of the commit; its objects: ~/Documents/compiler or the organization's fork), so bootstrap builds the front end again. Up to 60 jobs; `uptime` first; back off above 150.
In this order, telling "main" after each step in one line, and at once when something fails:
1. bootstrap, `cerastes --version`, `--selftest`, `format.sh --check`, `run_tests.py --check-headers`.
2. The four measurements (a) to (d) of S/edg-pin/commands.md: every last line as expected there (stdlib_macros' counts differ if the second commit is in: then 0 differences not listed).
3. With the prover, -j 40: `run_tests.py tests/annotations tests/scalar tests/vlibc tests/il tests/edg-smoke doc/modules/ROOT/examples` (tests/memory is left to the joint full check), then the pass `--stdlib=libc++` over the same paths.
4. The programs whose closing the two branches owe each other, one line each with what the driver says: internal/pending/cxx-library/s2/audit-w1/ sl3b, wv (with --stdlib=libc++), sz, w4, w5; audit-w3/ e1, e2; audit-w2b/ ub1, ub2, nr3, nr4, z3b; counsel-2/ n5v, n6v (refused only if the second commit is in).
5. `run_selftests.py --jobs 40` whole, last.
Report S/join-check-report.md, 30 lines, logs under S/join-check/.
