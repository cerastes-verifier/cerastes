# test-mutator-b, M4.7 session 5, report 3 (question 749's tests, on snapshot q1)

W = the worktree; S = W/build/m4.7/s5; B = S/test-mutator-b. [R] = run or read this session. Nothing written under W/tests or W/doc for this task.

## Outcome
Ready to land in **S/q749-final/** (31 files), laid out as under W: 28 q749 tests in tests/memory{,/negative}/, the rewritten pin beside them, and the page example pair in doc/modules/ROOT/examples/memory/.
Run on frozen/q1 from S/q749-wt with 2 jobs: **96 passed, 0 failed, 0 skipped** (native-ok: clang 16, GCC 16) [R: B/q749.log]. `--check-headers` there: 12,344 of 12,344 ok [R].
Landing: copy S/q749-final/{tests,doc} over W (the pin replaces the file of its name). No q749 test names a Part R test as its twin.

## Corrections
His report names two wrong predictions (three failing runs: one of them in both modes); I found no third in it (the site table has no test) [R: B's diff of his copies differs from the originals in the twin lines only].

| file | change | reason |
|---|---|---|
| fnptr_kconst_callee_holds | `both(table, 0)` reads `table[i]` with a parameter `int i` under `0 <= i < 2`; expect line unchanged (`permission @ L33`) | C folds `table[0] != NULL` to 1, so the callee held nothing |
| fnptr_kconst_reject_member | tag `unsupported_declaration` | the struct member reader's existing text |
| fnptr_kconst_reject_drop_const_return | `// c-only:` line | the harness wants both modes or a reason; C warns and the back end refuses, C++ errors |
| fnptr_kconst_reject_drop_const_return_cpp | renamed `.c` to `.cpp` (content unchanged) | a C++-only test; a `.c` file must run in both modes or be c-only |

## The pin (tests/memory/negative/fnptr_cell_reject_pointer_to_const_cell.c)
The `@ L16` expect line is gone, `@ L23` stays and the code lines do not move (a comment line above `param` takes the header line's place). Pins line and pre-registration line reworded: a `const` local whose address is taken is refused (`p`); `param` is accepted since 749. The `// <- here` on `param` is removed.

## The page pair
- function_pointer_table_pass.c: `verified`, `native-ok`, both modes. Tags `table`, `pass` (`all_set`, `run_all(step_fn *const *t, int n, int x)` over `reads_range(t, n)` with the quantifier, a loop with invariant, `main`).
- function_pointer_table_pass_error.c: `error precondition @ L39`, tag `source`. It shows what the other error example does not: the quantifier is proved at the call, over the range asked for (`run_first(steps, 1, 10)` passes, `run_first(steps, 2, 10)` over `{add_one, NULL}` does not). Drop it if the page does not want it.
  Message [R]:
      function_pointer_table_pass_error.c:39: error: precondition: the precondition of `run_first` may not hold
      function_pointer_table_pass_error.c:28: note: this is the requirement of `run_first`

No process of mine left.
