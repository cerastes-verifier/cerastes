# test-mutator-g report 2 (M4.5f3 s3, Part G): the pre-registered tests for Audit G's findings (not run)

**Outcome.** 13 new test files written and pre-registered; NOT RUN (no build asked for, none used). `run_tests.py --check-headers`: 8962 of 8962 ok [R]. Each .c test also compiles clean as C23 (gcc-16, clang-21) and as C++20 (g++-16, clang++-21) with `-Wall -Wextra -Werror -Iinclude` [R: -fsyntax-only]. Generator: build/m4.5f3/s3/test-mutator-g/gen2.py (one-shot; the line numbers of the expect lines are computed from the `// <- here` markers). Task 3 still waits for g2. No process running.

## (1) Audit G should-fix 2: the automatic `sq_in` loop invariant
- `tests/annotations/ghost_seq_range_after_loop.c`: `verified`, native-ok, both modes: the auditor's probe i01 (a `signed char` sequence ghost kept by a loop, then `first_or_zero(s)` after it; the implied `requires` is the element range, provable only from the automatic invariant).
- `tests/annotations/negative/ghost_seq_range_loop_overflow.c`: twin, `error conversion @ L23` (the loop appends `cerastes_seq_of(signed char, 200)`). UNSURE [I]: the automatic `sq_in` invariant is not preserved by that element either; if Silicon reports a second error (invariant-preserved) the test fails with an extra error and I report it, not correct it.

## (2) Audit G note 5
- `tests/annotations/negative/ghost_reject_if_constexpr_selected.cpp` (c++20): `rejected cerastes-ghost @ L13`, the ghost local in the selected branch of `if constexpr (true)` (the audit's f03; the `check g == 2` after it is not reached). Twin ghost_int_earlier_value.c.

## (3) The preprocessor channel (record 0074 item 18's new paragraph)
**Tag placeholder: every expect line below reads `rejected cerastes-annotation_macro_changed @ L<line>`; that tag is a placeholder, stated in each file's `Pre-registered` header line. The edg-backend reports the real tag; I correct the form (the tag), never a line or the verdict, after the first run.** Both modes, native-ok, in `tests/annotations/negative/` unless noted. Pre-registered: one rejection per `__COUNTER__` token / `_Pragma` operator, at its own line (so two tokens, two expect lines); if the reader reports only the first token per file that is a mismatch I report, not a correction [I].
| test | tokens refused (line) | twin |
|---|---|---|
| pp_counter_ghost.c (m01) | L13 (ghost initializer), L14 (real code) | pp_counter_in_comment_string.c |
| pp_counter_check.c (m02) | L13 (`CERASTES_CHECK`), L14 (code) | same |
| pp_counter_macro_def.c | L9: the `#define NEXT_ID __COUNTER__` line only (uses in a ghost initializer and code are not reported) | same |
| pp_counter_code_only.c | L12, `__COUNTER__` in real code only | same |
| pp_pragma_ghost.c (m07) | L14, L17 (`push_macro`, `pop_macro` in two ghost initializers around a real `#define N 2`) | pp_pragma_in_comment_string.c |
| pp_pragma_check.c (m08) | L14, L17 (the same pair in two checks) | same |
| pp_pragma_code_only.c | L13, `_Pragma` in a statement of real code only | same |
| pp_pragma_user_header.c | `tests/annotations/headers/pp_pragma.h:L1` and `:L2` (two macros holding `_Pragma`, a non-system header, used in two ghost initializers of the test) | same |
(Line numbers checked against the files and their expect lines.)
Twins that must NOT be refused, `tests/annotations/pp_counter_in_comment_string.c` and `pp_pragma_in_comment_string.c`: `verified`, native-ok, both modes: the word in a line comment, a block comment and a string literal (an unused `#define DOC "..."`), with a ghost local and a `check` beside them. Not covered: the word inside a string literal in real code (e.g. `const char* s = "..."`): I kept the string in a macro because I did not know whether the verifier reads a string object; say if you want that form too. New header `tests/annotations/headers/pp_pragma.h` (not a test).

## Files
New in tests/: the 13 above (`annotations/ghost_seq_range_after_loop.c`, `annotations/pp_{counter,pragma}_in_comment_string.c`, `annotations/negative/{ghost_seq_range_loop_overflow.c, ghost_reject_if_constexpr_selected.cpp, pp_counter_ghost.c, pp_counter_check.c, pp_counter_macro_def.c, pp_counter_code_only.c, pp_pragma_ghost.c, pp_pragma_check.c, pp_pragma_code_only.c, pp_pragma_user_header.c}`) and `annotations/headers/pp_pragma.h`. Nothing else touched in this round.
