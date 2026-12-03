Your role is test-mutator, instance 2. You continue from build/m4.5e2/test-mutator-state.md (instance 1's, ended at a
task boundary): read it first, then its reports build/m4.5e2/test-mutator-report-1.md to -5.md (Step 0's R1 to R3,
the compiler cells, Part A's and Part B's tests and every registered row). Yours: tests/** (exactly the Flips of the
plan's section 11), tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py,
scripts/rejections.py and scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the
example files under doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/. You hold
scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs outside the window). Keep
build/m4.5e2/test-mutator-state.md current (append an "instance 2" section). Your reports are numbered on:
build/m4.5e2/test-mutator-report-6.md and up.

Read: the plan's sections 3 (item 6), 4, 10, 11 and the test-mutator column of section 8 for Parts A and B; record
0065 items 1 to 6 as filed and amended (internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md; questions 468
to 476 are settled); tests/README.md; edg-backend's end-to-end probe, build/m4.5e2/edg-backend-report-6.md.

Task 6: correct Part A's new files after the end-to-end probe (they are new files: their programs, and under
question 160 their expectations, may be corrected; list every correction in report 6). Register every changed row
before any run. Native-compile changed positives as before. No new test runs until I say the joined build is ready.
(a) `row_step` in ptr_arith_add_param.c (`(*(m + i))[0]`): a dereference of a row pointer stays rejected, as `*m` of
    a row parameter is (record 0064 item 13; record 0065 item 3: M8). Make `row_step` use `m + i` only as a value
    the record accepts (for example passed to a callee whose parameter takes rows, if `&m[1]` is accepted there today:
    measure it with the frozen binary first, and if not, drop `row_step` and its twin and say so), and pin
    `(*(m + i))[0]` as a rejection row in ptr_arith_reject_shapes.c (tag from the probe: unsupported_expression).
(b) `addr_of_deref` (`&*(p + i)`): C folds it to `p + i`; C++ keeps `&*e`, which today's encoder rejects in C++ as it
    rejects `&*p` (the address of anything but a local or a member). Keep it a C-only positive (and its twin C only),
    and pin the C++ form as a rejection row (c++20 only, the probe's text and tag). M8.
(c) `span` in ptr_arith_diff.c (`&a[3] - &a[1]` over a LOCAL array): C's front end folds it to an integer constant,
    which keeps today's rejection (question 474, M8). Rewrite `span` so the difference is not folded (pointer
    variables), and add the folded local form to ptr_arith_reject_folded.c as a C-only row (in C++ it is not folded
    and verifies: add it to a positive in C++ only if you want; say which).
(d) `use_pure` in ptr_arith_reject_shapes.c: a `pure` function cannot be called from code (front-end error
    `spec_call_in_code`), which stopped the whole file at the front end. Remove it from that file; its guard is
    reachable only in annotations, where `p + 1` is refused by Part C's text anyway: put `CERASTES_CHECK(pick(p + 1,
    0))` in ptr_arith_reject_annotation.c or an existing annotation pin of yours with the row it draws (Part C's
    refusal, unsupported_expression).
(e) ptr_arith_reject_pointee.c: `void *` and function-pointer PARAMETERS are rejected at their declarations, so the
    rows never reached arithmetic. Rewrite with casts in the expression over `int *` parameters (`(void *)p + 1`,
    `(void *)p - (void *)q`, `(void *)p < (void *)q`, `vp++` on a local `void *vp = (void *)p;` if a `void *` local is
    accepted today, else drop it), C only; drop the function-pointer rows if no function pointer can reach
    arithmetic (say so). Same for ptr_step_reject_pointee.c (Part B).
(f) ptr_arith_diff_two_objects.c L20 (`p - q` of two unrelated owned parameters): it fails at `pointer-comparison` and
    then at `overflow` on the same line (Silicon assumes the failed one-object row and goes on; nothing bounds two
    unrelated blocks' offsets). Add the `overflow` row at L20 (question 160: its designed reason, a neighbouring
    category) and say so.
Task 7 (later, when I say the joined build is ready and builds are held): run Part A's new files once, timed, in
lane work; report every time over 60 s, stop at any over 120 s; apply Flips A then.
