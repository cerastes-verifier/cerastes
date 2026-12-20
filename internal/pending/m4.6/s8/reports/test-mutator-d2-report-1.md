# test-mutator-d2 report 1: all 25 doc examples verify as written; 0 changed

Outcome [R]: through the frozen binaries `build/m4.6/s8/frozen/a` (wrapper `test-mutator-d/wrap.py`, a copy of test-mutator-a's with its own env file), `run_tests.py -v -j 5` over the 25 files: **118 passed, 0 failed, 0 skipped**, native-ok runs clang 33, GCC 33, wall **4m19.9s** (log `build/m4.6/s8/test-mutator-d/run1.log`). No example was edited (no expect line, no body). The runner is handed back (nothing of mine is running).

## Verdicts and times [R]
The harness prints per-file verdicts only (-v shows no tool output on a pass), so each file's time is a separate direct run `frozen/a/cerastes verify <file> --std=<mode>` (4 in parallel, so times are inflated by load; `test-mutator-d/msg/times*.txt`). Secs (c23 / c++20):
| example | verdict | secs c23 / c++20 |
|---|---|---|
| tutorial/strings_strlen.c | verified | 14.5 / 14.1 |
| tutorial/strings_strlen_unterminated_error.c | error out-of-bounds @ L25 | 10.6 / 10.8 |
| tutorial/strings_literal.c | verified | 11.4 / 11.4 |
| tutorial/strings_literal_write_error.c (c-only) | error permission @ L13 | 8.3 / - |
| tutorial/strings_table.c | verified | 6.7 / 6.8 |
| tutorial/strings_upcase.c | verified | 18.3 / 16.4 |
| tutorial/strings_upcase_zero_error.c | error invariant-preserved @ L24 | 15.0 / 13.1 |
| tutorial/strings_library.c | verified | 155.7 / 71.7 (the slowest; 4 strcmp/memcpy functions) |
| tutorial/strings_heap_copy.c | verified | 26.3 / 26.9 |
| tutorial/strings_heap_copy_short_error.c | error permission @ L19 | 17.4 / 17.7 |
| tutorial/strings_args.c | verified | 7.1 / 7.2 |
| tutorial/strings_args_chars_error.c | two errors at L13 (out-of-bounds, permission) | 7.4 / 8.1 |
| annotations/strings_atoms.c | verified | 12.4 / 11.4 |
| annotations/strings_call_shapes.c | verified | 11.1 / 10.9 |
| annotations/strings_cpp.cpp | verified (c++20 only) | - / 11.8 |
| memory/literal_read.c | verified | 8.1 / 8.6 |
| memory/const_arrays.c | verified | 11.0 / 11.2 |
| memory/heap_char_buffer.c | verified | 9.2 / 8.9 |
| memory/main_args.c | verified | 8.5 / 8.2 |
| verifying/string_h.c | verified | 55.1 / 73.8 |
| verifying/string_h_overlap_error.c | error permission @ L14 | 15.3 / 12.4 |
| error-messages/string_untied_rejected.c | rejected cerastes-string @ L30 (no Silicon) | 0.05 / 0.10 |
| error-messages/string_untied_fixed.c | verified | 23.7 / 19.2 |
| error-messages/byte_range_rejected.c | rejected cerastes-byte_range @ L14 (no Silicon) | 0.13 / 0.20 |
| error-messages/byte_range_fixed.c | verified | 22.1 / 22.1 |
Each error/rejected example gives the same lines in both modes except where noted.

## The exact driver lines (for the pages) [R] (files `test-mutator-d/msg/<name>_<mode>.out`)
Paths below are as run from the worktree root.
- strings_strlen_unterminated_error.c (exit 1):
  `doc/modules/ROOT/examples/tutorial/strings_strlen_unterminated_error.c:25: error: out-of-bounds: the buffer passed as a string is not shown to hold a terminator`
- strings_literal_write_error.c (c23 only):
  `doc/modules/ROOT/examples/tutorial/strings_literal_write_error.c:13: error: permission: writes `*(s + 1)` without owning it: the object it points to may have ended, or is a string literal, which no program may write`
- strings_upcase_zero_error.c:
  `doc/modules/ROOT/examples/tutorial/strings_upcase_zero_error.c:24: error: invariant-preserved: this loop invariant may not be preserved by an iteration`
- strings_heap_copy_short_error.c:
  `doc/modules/ROOT/examples/tutorial/strings_heap_copy_short_error.c:19: error: permission: calls `strcpy`, which needs to own the range the pointer points to, without owning it`
- strings_args_chars_error.c (two lines, both L13, both modes):
  `...strings_args_chars_error.c:13: error: out-of-bounds: reads `argv[0][0]` outside the object `argv[0]` points into`
  `...strings_args_chars_error.c:13: error: permission: reads `argv[0][0]` without owning it: the object it points to may have ended`
- string_h_overlap_error.c:
  `doc/modules/ROOT/examples/verifying/string_h_overlap_error.c:14: error: permission: passes `a[2..5)` and `a[0..3)` to `memcpy`, which may be one object, once to own it`
- string_untied_rejected.c (exit 2, a front-end diagnostic, with the source line and caret):
  ```
  "doc/modules/ROOT/examples/error-messages/string_untied_rejected.c", line 30: error #cerastes-string: cerastes cannot tell which buffer holds this string: the pointer "q" is assigned after its declaration other than by `++`, `--`, `+=` or `-=`, or has its address taken (a pointer local is tied to the buffer it was initialized from while it is only stepped: M8, record 0075 item 6) (record 0075)
      return my_strlen(q);
                       ^

  1 error detected in the compilation of "doc/modules/ROOT/examples/error-messages/string_untied_rejected.c".
  ```
- byte_range_rejected.c (exit 2). **The two modes differ in the parameter's name**: c23 says `` `__dest` ``, c++20 says `` `arg1` ``:
  ```
  "doc/modules/ROOT/examples/error-messages/byte_range_rejected.c", line 14: error #cerastes-byte_range: the argument for `__dest` of "memcpy" is a `int *`: a byte range of a library routine is a pointer to plain `char` (a pointer to `signed char`, `unsigned char`, `int` or any other type: M8) (record 0075 item 12)
      memcpy(a, b, sizeof a);
             ^

  1 error detected in the compilation of "doc/modules/ROOT/examples/error-messages/byte_range_rejected.c".
  ```
  (c++20: the same with `arg1` for `__dest`.) A page should quote the c23 text or elide the name. Also the message reads "is a `int *`" (the article is the driver's).

## check_doc_examples [R] (`python3 scripts/check_doc_examples.py`): FAILED, 5 problems
- 2 orphans, both mine: `tutorial/strings_heap_copy_short_error.c` and `tutorial/strings_upcase_zero_error.c` (no page includes them; the other 23 are included). Include or delete.
- 3 markup problems in the orchestrator's pages (not examples): `pages/memory.adoc:1764` (a doubled formatting mark opens unconstrained formatting: `__FILE__`, `__DATE__`, `__TIME__` need a literal span `+...+`); `pages/verifying.adoc:322` (a line starting with a space after the `----` block closes: an indented paragraph is a literal block; the line is " The C library declares the parameters of `memcpy` and `strcpy` `restrict`..."); `pages/verifying.adoc:338` (`__OPTIMIZE__` / `_FORTIFY_SOURCE`, the same doubled-mark rule).

## Notes
- Question the orchestrator decided: strings_args_chars_error.c keeps two errors at one line; the _fixed twins stay (both included by pages).
- Processes: none of mine running (checked `pgrep`); the wrapper env file is `build/m4.6/s8/test-mutator-d/env-rt.sh`. Files changed: only files under build/m4.6/s8/test-mutator-d/ in this run (the 25 examples are unchanged since report 1).
