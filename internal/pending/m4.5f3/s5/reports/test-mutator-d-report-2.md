# test-mutator-d report 2 (session 5, Part D examples): the run; all 24 files pass first time, no correction

Build: `build/cerastes` sha256 09b13dfa (= frozen/a) [R: `sha256sum build/cerastes`].

## Results [R]
- `scripts/run_tests.py -j 4` on the 24 files (list: `build/m4.5f3/s5/test-mutator-d/files.txt`, output `run1.txt`): **108 passed, 0 failed, 0 skipped, native-ok runs: clang 28, GCC 28**; real 1m56s (user 16m33s).
- `scripts/run_tests.py --check-headers`: 9236 of 9236 headers ok, 0 orphan golden files, 1 skipped (the existing tests/differential/verifast skip).
- `scripts/check_doc_examples.py`: OK: 29 pages, 545 source blocks, 546 example includes, 492 examples, 0 problems (so the pages' includes of the new tags all resolve, and no new file is an orphan).
- **No question-160 correction: every `expect:` line is as first written.** Item 5 fails at L21 with only the first step removed, so the fallback (both steps removed) was not needed. The UNSURE items of report 1 (2, 3, 5, 12, 13, 15, 21) all passed: item 13's length-only `ensures` verifies and its error is the row at the `requires`; item 15's raw ghost local verifies; item 12 mixes `int` and `long long` fine.
- No process of mine is running (`ps` check).

## `build/cerastes verify <file>` (C23, default), exact output (full file: `build/m4.5f3/s5/test-mutator-d/verify-out.txt`)
```
##### tutorial/sequences_pop_wrong_ensures_error.c   [exit 1]
doc/modules/ROOT/examples/tutorial/sequences_pop_wrong_ensures_error.c:61: error: postcondition: the postcondition of `stack_pop` may not hold
doc/modules/ROOT/examples/tutorial/sequences_pop_wrong_ensures_error.c:52: note: this is the postcondition
##### tutorial/sequences_pop_empty_error.c   [exit 1]
doc/modules/ROOT/examples/tutorial/sequences_pop_empty_error.c:119: error: precondition: the precondition of `stack_pop` may not hold
doc/modules/ROOT/examples/tutorial/sequences_pop_empty_error.c:84: note: this is the requirement of `stack_pop`
##### tutorial/sequences_sum_no_step_error.c   [exit 1]
doc/modules/ROOT/examples/tutorial/sequences_sum_no_step_error.c:21: error: check: this `check` may not hold
##### tutorial/sequences_sum_prefix_no_lemma_error.c   [exit 1]
doc/modules/ROOT/examples/tutorial/sequences_sum_prefix_no_lemma_error.c:40: error: invariant-preserved: this loop invariant may not be preserved by an iteration
##### annotations/seq_at_out_of_bounds_error.c   [exit 1]
doc/modules/ROOT/examples/annotations/seq_at_out_of_bounds_error.c:12: error: out-of-bounds: in `cerastes_seq_at(..., ...)`: the index may be outside the sequence (0 to its length minus one)
##### annotations/seq_len_conversion_error.c   [exit 1]
doc/modules/ROOT/examples/annotations/seq_len_conversion_error.c:11: error: conversion: in `cerastes_seq_len(...)`: the length of the sequence may not fit in `unsigned long`
##### annotations/seq_callee_ensures_error.c   [exit 1]
doc/modules/ROOT/examples/annotations/seq_callee_ensures_error.c:15: error: out-of-bounds: in `cerastes_seq_at(tbl(), ...)`: the index may be outside the sequence (0 to its length minus one)
##### annotations/lemma_wrong_ensures_error.c   [exit 1]
doc/modules/ROOT/examples/annotations/lemma_wrong_ensures_error.c:26: error: postcondition: the postcondition of `clamp_fixed` may not hold
doc/modules/ROOT/examples/annotations/lemma_wrong_ensures_error.c:19: note: this is the postcondition
##### annotations/lemma_no_decreases_rejected.c   [exit 2]
"doc/modules/ROOT/examples/annotations/lemma_no_decreases_rejected.c", line 18: error #cerastes-missing_decreases: function "dbl_is_twice" is recursive (it calls itself) and has no termination measure: write CERASTES_DECREASES(...) after its parameter list (decision 0013)
  CERASTES_LEMMA(void dbl_is_twice(int n)
  ^

1 error detected in the compilation of "doc/modules/ROOT/examples/annotations/lemma_no_decreases_rejected.c".
##### verifying/pp_counter_rejected.c   [exit 2]
"doc/modules/ROOT/examples/verifying/pp_counter_rejected.c", line 11: error #cerastes-preprocessor_state_change: "__COUNTER__" changes the state of the preprocessor when it is expanded, and cerastes expands the arguments of the annotation macros where another compiler does not, so cerastes would read another program than the one that is built: it is not allowed in a program cerastes verifies (decision 0074 item 18)
    int x = __COUNTER__;
            ^

1 error detected in the compilation of "doc/modules/ROOT/examples/verifying/pp_counter_rejected.c".
##### tutorial/sequences_stack.c   [exit 0]
doc/modules/ROOT/examples/tutorial/sequences_stack.c: verified (9 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
##### tutorial/sequences_ghost_local.c   [exit 0]
doc/modules/ROOT/examples/tutorial/sequences_ghost_local.c: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
##### tutorial/sequences_sum.c   [exit 0]
doc/modules/ROOT/examples/tutorial/sequences_sum.c: verified (2 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
##### tutorial/sequences_sum_prefix.c   [exit 0]
doc/modules/ROOT/examples/tutorial/sequences_sum_prefix.c: verified (3 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```
Page-facing remarks: the two rejections print the source line indented with 4 spaces and a caret line, not the 2-space source indent (the front end's display); the `conversion` message says `unsigned long` (size_t on this machine, Linux x86-64), which a page that shows it should say is platform-dependent.
