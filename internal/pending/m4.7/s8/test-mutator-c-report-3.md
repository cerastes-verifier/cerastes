# test-mutator-c report 3: question 841, the drafts run on frozen/q841b

Outcome: all 28 drafts pass. `run_tests.py -v -j 4` in S/tmc-841 (testwt.sh, refs/tmp/m4.7-s8-fq3, q841b, the drafts): 77 passed, 0 failed, native-ok clang 10, GCC 10 [R, S/test-mutator-c/q841.log; SHA256SUMS of q841b checked OK].
Lint (W/scripts/lint_viper.py, the working tree's, --jobs 1) over the kept Viper of the 5 positives and 4 error twins: 18 files clean [R].
Vacuity: a `CERASTES_CHECK(1 == 2)` at the end of EVERY function with a body in each of the 5 positives (the `static inline` of the header through a probe copy of the header): each fails as `error check` at exactly its line, no other error, both modes [R, S/test-mutator-c/q841-out/probe_*].
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8. Drafts: S/test-mutator/Q841 (generator S/test-mutator-c/gen841.py).

## Changes since report 2
- Question 160, one line corrected: negative/static_header_named_by_macro.c, `@ tests/memory/headers/static_header_named_by_macro.h:L5` -> `@ L7` (its own `#define WHICH_SLOT slot`). The `// <- here` marker moved with it.
- Added: constant_above (enumerator), constant_above_const (`static const int`); `constants` stays their positive (their `twin:`).
- Added, EXTRA (drop it if unwanted): sizeof_type, a `static` array named only in `sizeof(__typeof__(buffer))` in a header contract: the record says the walk reads the operand of `sizeof`, `typeof`, `decltype`, and no other draft pins that.

## Table (files `static_header_<name>`; headers under tests/memory/headers/; seconds c23/c++20, 4 at a time)
| name | expectation (rejected = cerastes-unsupported_annotation) | names | s |
|---|---|---|---|
| extern.c | verified | | 4.1/4.2 |
| extern_wrong.c | error check @ L24 | | 4.8/4.9 |
| inline.c | verified | | 3.4/3.5 |
| inline_wrong.c | error check @ L12 | | 3.5/3.6 |
| constants.c | verified | | 4.5/4.6 |
| constants_wrong.c | error check @ L16 | | 5.3/5.3 |
| own_tick.c | verified | | 5.0/4.9 |
| own_tick_wrong.c | error postcondition @ L20 | | 4.0/4.3 |
| own_macro_argument.c | verified (twin-exempt) | | 3.2/3.4 |
| variable.c | rejected @ h:L7, h:L8 | counter | 0.1/0.2 |
| address.c | rejected @ h:L7 | slot | 0.1/0.2 |
| function.c | rejected @ h:L12 | inc | 0.1/0.1 |
| function_type.c | rejected @ h:L17 | inc | 0.1/0.1 |
| redeclared.c | rejected @ h:L8 | inc | 0.1/0.1 |
| redeclared_variable.c (c23) | rejected @ h:L7 | slot | 0.1 |
| declared_above.c | rejected @ h:L5 | slot | 0.1/0.2 |
| named_here.c | rejected @ L12 | slot | 0.1/0.1 |
| macro.c | rejected @ h:L4 | slot | 0.1/0.1 |
| named_by_macro.c | rejected @ L7 | slot | 0.1/0.1 |
| command_line.c | rejected @ L13 | slot | 0.1/0.1 |
| definition.c | rejected @ h:L7 | slot | 0.1/0.2 |
| const_functions.c | rejected @ h:L19 | tab | 0.1/0.1 |
| spec_function.c | rejected @ h:L7 | ok | 0.1/0.1 |
| constant_above.c | rejected @ h:L5 | LIMIT | 0.1/0.1 |
| constant_above_const.c | rejected @ h:L5 | limit | 0.1/0.1 |
| sizeof_type.c | rejected @ h:L5 | buffer | 0.1/0.1 |
| unnamed_namespace.cpp (c++20) | rejected @ h:L9 | slot | 0.2 |
| inline_function.cpp (c++20) | rejected @ h:L7 | slot | 0.1 |

"names": the object that the message names, read in each output [R]. Each rejected file prints exactly the listed diagnostics.

## Left behind
- S/tmc-841 is a registered git worktree (made as told); the probe files are removed from it. Remove it at the session's cleanup.
- No process of mine is left. A `cerastes-vir-selftest` of frozen/q841b (pid 1892812) was running at 02:03Z: not mine, not touched.
- Not run: check.sh, the other lints, any mutation.
