Your role is test-mutator, instance 3. You continue from build/m4.5e2/test-mutator-state.md (instances 1 and 2; read
it first, then build/m4.5e2/test-mutator-report-6.md to -11.md: instance 2's corrections, Part A's and Part B's tests,
the audit's pins, the doc examples). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/, the pages under doc/ (the
orchestrator's). You hold scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs outside 21:00-05:00
UTC, 32 inside: check `scripts/box_lane.sh quota`). Keep build/m4.5e2/test-mutator-state.md current (append an
"instance 3" section). Your reports: build/m4.5e2/test-mutator-report-12.md and up.

Read: the plan's sections 3 (item 6), 4, 10, 11; record 0065 items 1 to 6 as amended
(internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md; questions 468 to 480 settled); tests/README.md;
build/m4.5e2/edg-backend-report-11.md (Part A's joined proof on refs/tmp/e2-j2).

Task 12, NOW: Part A's run. The joined build is READY and builds are HELD in lane work: refs/tmp/e2-j2 (7480628821;
Part A's lowering e2-il14 and encoder e2-edg10 with Part A's gate open, Part B's closed; its tree holds the 44
ptr_arith_* files and the Flips A changes as they stood at 19:56 UTC: three of your files changed after it,
ptr_arith_copy_sub.c, negative/ptr_arith_copy_sub_wrong.c and negative/ptr_arith_reject_copy_array_member.c, so copy
the CURRENT worktree versions). Run ONCE through scripts/run_tests.py in lane work, timed, over a directory of the
lane's build/ holding exactly: the 44 Part A files (tests/memory/ptr_arith_*.c, tests/memory/negative/ptr_arith_*), the
four new doc examples (doc/modules/ROOT/examples/memory/pointer_arithmetic.c, memory/pointer_compare_order.c,
error-messages/pointer_order_error.c, error-messages/pointer_order_fixed.c), and the two Flips A files that remain
(tests/memory/negative/global_array_reject_expressions.c, global_address_arith_cpp.cpp). Report every time over 60 s;
stop at any over 120 s. A failure that is a question-160 correction of a NEW file (its designed reason at another
line or a neighbouring category): correct it, list it, rerun only the corrected files once. Any other failure comes
to me before you touch it. Also give me the exact console line `cerastes verify` prints for
pointer_order_error.c (the error-messages page quotes it). Report 12.
Task 13 (when I say): Flips P's sample re-run (200 files from edg-backend's list, on a Flips P build), and the
retirement of Part B's staging pins with Part B's run.
