# test-mutator-679b report 1 (M4.6 session 11): items 1 (no-build checks) and 2

## Outcome
Both lists are updated and written; no committed test or expectation changed; `git diff --stat -- tests/annotations` is empty [R].
`run_tests.py --check-headers`: 11102 of 11102 headers ok, 0 orphan goldens [R]. No run_tests run; nothing run against c2/c2b/c3.
Lists: `build/m4.6/s11/test-mutator-679b/jobB-files.txt` (56 lines), `jobC-files.txt` (29 lines). Drafts in
`test-mutator-679/reexpect/` deleted.

## Job B (679)
- Removed from the list: `config_read_command_line_paste_gate_utf8.c` (unchanged, so not in the commit).
- Holds no Job C file [R: the two lists are disjoint]; every untracked file under tests/, doc examples, scripts/ is in one list
  (the heldgroup move's long/ file aside) [R].
- Gap found and closed: rule (6)'s lone `%` had no pin at all. New: `negative/source_assertion_percent_{before_paste,as_argument,last}.c`
  and the neighbour `source_percent_operator.c` (remainder, `%=`, `<% %>`, `%` at a line end in code). Also the floor on `#import`
  (`negative/source_import_comment_two_lines.c`).
- Not pinned by a file, by choice: the floor on `#embed` (record 0075 item 10 (h) refuses a written `#embed` anyway), a CR in a
  `-D` value and a system macro's text (the driver self-test has CR cases for macro text, selftest.cpp L1800 [R]).
- The two null-character tests are untouched: waiting for your word.

## Job C (683), reworked for the per-use rule
- Must-fail: `source_comma_paste_count.c` (L15, `return COUNT();`), `_empty_argument.c` (`F(0, )`, L15), `_named_parameter.c`
  (`N(0, )`, L15), `_through_macro.c` (`W()`, L16), `_on_if_line.c` (`#if F(0, ) == 1`, L11).
- Must-verify: `source_comma_paste_uses.c` (`F(0)`, `F(0, 7)`, `N(0)`, `N(0, 7)`, `F(0, E)` with empty `E`; r == 12122),
  `source_comma_paste_unused.c` (moved out of negative/). The `__VA_OPT__(,)` pair is unchanged.
- Also new: `negative/source_line_command_line.c` (`-DLN=__LINE__`, `@ none`: (b) in a -D macro had no pin);
  `negative/source_predicate_name_in_if.c` (`#if !HOST`, L10, the `#if` line) and neighbour
  `source_predicate_names_outside_conditions.c`. `source_assertion_formed_by_paste.c`: `Pins` line corrected (the predicate name
  refuses that line first; `(f)` alone is pinned by `source_paste_reached_from_if.c`).
- Native values [R: gcc-16 and clang-21, c23 and c++20, -Wall -Wextra]: uses 12122 everywhere; the wrong programs give 2 where the
  header says 1 (`COUNT()` is 1 for clang++ c++20); `#if F(0, ) == 1` is false for both compilers. EDG stock `-E`: 1 for `F(0, )`,
  `N(0, )`, `COUNT()`, `W()`; `F(0, E)` keeps the comma in all three, so your acceptance condition "holds a token as written" holds.
- All new files reach Silicon on frozen/base (no-Silicon hook, both modes, no warning): they are clean for the front end [R].

## Need from you (nothing blocks)
1. A `-D` macro with the comma form: the implementer's code before the rework refuses it at the definition, `@ none`, used or
   not. Under per use, which is it: the use's line, or `@ none`? Not pinned; I add the pin when you say.
2. `_through_macro.c` pins the line of `W()` in the program, not the `#define` of `W` that holds `F(0, x)`. Please pass that to
   edg-backend-683.
3. For 683's review [I]: a comma-form macro used inside another macro's ARGUMENT (`assert(F(0) == 1)`, a logging macro inside an
   annotation) may have a parent invocation record and be refused. Fail closed, but a user may meet it; I did not probe or pin it.
4. Every comma-form macro holds `##`, so (f) also names a use on a `#if` line: the `#if` part of (a) has no independent pin, and a
   mutant of it would survive.

## Next (on your word)
Job B's changed files on c2b, all of Job C's on c3, and the harness self-tests `AmbiguousSourceTextTests`,
`SourceBytesOfTestFilesTests`.
