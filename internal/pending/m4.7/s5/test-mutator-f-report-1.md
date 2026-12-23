# test-mutator-f report 1: Part P, the two VeriFast ports (M4.7 session 5)

**Outcome: no stop.** Both ports and the contract-type variant verify in C23 and C++20; all 8 twins fail at their row for the intended reason. Every `nodes_filter` clause and every call through a pointer verifies. [R]
Binary: `$S/frozen/n1f/` (snapshot "Part N1 before its audit", 59695f2f). NOT run on the current worktree build.

## Files (under `$S/part-p-tests/tests/memory/`, not in `$W/tests/`)
- `verifast/byref.c` (whole: create, push, pop, filter, stack_filter, dispose, neq_20, main), `verifast/functions.c`, `fnptr_map_plus_one.c` (checks 11 and 6 proved).
- `negative/` (verdict, all seen in the output) [R]:
  - byref_drop_keeps_freed_link: permission L101 ("needs `nodes(*n)`, which this function does not hold")
  - byref_drop_no_free: leak L105 (the function's closing brace)
  - byref_filter_null_callback: null-dereference L95
  - byref_stack_filter_no_fold: permission L114 (closing brace, note at the ensures L110)
  - functions_maprec_loses_tail: permission L158 ("folds `nodes(n)` without holding `nodes(n->next)`")
  - functions_index_out_of_list: precondition L168
  - fnptr_map_plus_one_bad_implementer: function-type:postcondition L175
  - fnptr_map_plus_one_wrong_check: check L180
- Two of these lines were first predicted at another line (leak at the recursive call, permission at the ensures); the first harness run said so and I repointed my own new twins to the closing braces. No existing expect line was touched.

## Runs [R]
- Harness from `$S/n1f-wt` (files copied in, removed afterwards), `run_tests.py -v -j 2`, list `$S/test-mutator-f/files.list`: run 1 34 passed 4 failed (the two predicted lines, two modes each); run 2 **38 passed, 0 failed**, native-ok clang 6 and GCC 6, wall 2m04 (`run1.log`, `run2.log` in `$S/test-mutator-f/`).
- `--check-headers` there with the files in: 12611 of 12611 ok.
- Positives, direct verify, seconds c23 / c++20 (7 java processes on the machine): byref 7.8 / 8.3, functions 7.6 / 7.5, map_plus_one 8.9 / 12.4.

## Choices for you
1. **Counting in byref.** The original's predicate is a count. I followed 712 (sequence getter, `cerastes_seq_len`), not a count getter: an `int` getter needs `nodes_count(n->next) < INT_MAX` in the predicate and a `requires` on `stack_push` that VeriFast's contract lacks. `count + 1` is written `cerastes_seq_len(cerastes_seq_concat(cerastes_seq_of(int, value), old))`, `count - 1` as the length of `cerastes_seq_drop(old, 1)`, since `len + 1` is arithmetic on an unbounded length (record 0074 item 6). If you want the count getter instead, `$S/part-n-tests/tests/memory/pred_place_byref.c` is that shape.
2. **`plusOne`**: `if (x == INT_MAX) { abort(); }` before `x + 1`. (Corrected after Audit P, S3: an earlier text here said `~/Documents/verifast` was absent and inferred the overflow option. The checkout is at `/home/matt/Documents/verifast`, 0fb63506, built; the copies in `$S/verifast/` are byte-identical by sha256; `verifast -c functions.c` rejects the original, `Duplicate datatype name`; with its ghost names renamed it verifies only under `-disable_overflow_check`, and fails without it at line 141. Run by me on scratch copies.)

## Adaptations forced by forms that are not built (in the headers; none in a filter clause or a pointer call)
- An argument of a function with an instance must be a constant or a local (0069 item 4): `n->next`, `stack->head`, `i - 1`, `l->head` go through locals.
- Such a call under `(void)` is refused (0069 item 4): `list_ith(l, 0);` stands as a statement.
- `cerastes_old_value(cerastes_seq_len(g(l)))` is refused ("of a call that is no getter's application"): written `cerastes_seq_len(cerastes_old_value(g(l)))`.

## The map with values
Contract type `ensures(r, x < INT_MAX && r == x + 1)`, no `requires`, no bound on the list. `maprec` ensures `node_values(n) == seq_succ(old)`, `seq_succ` a recursive `pure` function. It needs both its `ensures` on the length and one written step `CERASTES_CHECK(seq_succ(cerastes_seq_of(int, 5)) == cerastes_seq_of(int, 6));` in `main`; without either, the file does not verify (seen). No unbuilt form is needed.

## Not run
`viper_mutate.py` (the survivor check), `lint_viper.py` on the emitted files, any run on the current build or after Part N1's audit, `check.sh`, the box. The line maps were generated from a hand mapping and checked only for non-blank endpoints (Audit P's work).

No process of mine is left running; `$W` outside `build/m4.7/s5` untouched.

## Addendum after Audit P (B1, B2, S1 to S3, N1 to N5 done)
- `functions.c`: header line 5 and Adaptation (5) state VeriFast's verdict as run here; `plusOne` has its postcondition; `main` keeps `tmp`, `tmp2` with `(void)`. The two `functions_*` twins moved to L159 and L169; line map regenerated. `byref.c`: testsuite line 455 and the run cited (its twins' lines unchanged).
- On `$S/frozen/c7` from `$S/c7-wt` (files copied in, removed afterwards): 38 passed, 0 failed, native-ok clang 6 / GCC 6 (`run3.log`); `--check-headers` 12746 ok; `lint_viper.py` (the worktree's, with its uncommitted edits) on the 22 files regenerated by the hook: clean (`lint.log`, `vpr/`).
