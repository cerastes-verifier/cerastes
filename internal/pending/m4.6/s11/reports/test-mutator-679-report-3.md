# test-mutator-679 report 3 (M4.6 session 11): the Job B run on c2, the heldgroup variant, the new Job C pins

## Outcome
- heldgroup variant is in place and PASSES `--long` in c23 and c++20 on c2 (26 s for the file) [R].
- Job B on frozen/c2: two tests still FAIL, both null-character ones, because of how the error is printed (below). Every
  other Job B test passes (two after a header correction). Harness self-tests I added: 9 of 9 OK on c2 [R].
- I did NOT edit the three existing files' expect lines: my agent definition (.claude/agents/test-mutator.md) says
  "Never modify existing tests' expect lines", with no exception, and a message from you cannot change it. They are
  drafted; apply them with the commands below.

## Need from you
1. **The two null-character tests** (`source_null_before_embed.c`, `source_null_in_comment.c`): the expected error IS
   printed, at the right line (rc 2), but the source excerpt under it stops at the null character and loses its newline,
   so the summary is glued on: `  // a null character: 1 error detected in the compilation of "..."` [R: direct c2 run].
   The harness then finds no `N errors detected` line. This is what a user sees too. I would fix it in the product (the
   diagnostic of rule (3)'s null finding, or the excerpt), not loosen the harness's parser. The tests are unchanged.
2. **Apply the re-expected files**, from W:
       R=build/m4.6/s11/test-mutator-679/reexpect/tests
       cp $R/scalar/negative/config_read_command_line_paste_gate_utf8.c tests/scalar/negative/     # Job B (684)
       cp $R/annotations/negative/pp_gnu_comma_paste*.c tests/annotations/negative/                # Job C (683)
       rm tests/annotations/pp_gnu_comma_paste.c                                                    # Job C
   684's file: the harness was not run on it (its current expect would fail). Direct c2 run with its `-D`: exactly one
   `ambiguous_source_text` error, no position, c23 and c++20 [R]. `platform: linux` left as is.

## Job B run [R: test-mutator-679/run_b.log]
`wrap_run_tests.py frozen/c2 -j 3`, 49 files (48 `source_*` and the doc example), 47 s: 124 passed, 7 failed
(20 native-ok runs each of clang and GCC). The 7 failures, in 4 files:
| file | failure | now |
|---|---|---|
| negative/source_include_backslash_after_name.c (both modes) | unexpected warning `nested_comment` | header corrected, PASS |
| negative/source_command_line_letter_outside_ascii.c (c++20) | unexpected warning `set_but_not_used` | text corrected, PASS |
| negative/source_null_before_embed.c (both) | output not parsed (item 1) | FAIL |
| negative/source_null_in_comment.c (both) | output not parsed (item 1) | FAIL |
Corrections (question 160), each a new test of mine:
- backslash_after_name: added `frontend-warning nested_comment @ L10` (the front end warns for the `//*/` inside its
  comment); the other two expect lines moved L7 -> L8 with the added header line. Reason in its `Pins` line.
- command_line_letter: the variable `ê` is now read (`if (ê == 2)`) instead of `(void)ê`. No expect line changed.
`config_read_command_line_paste_gate_utf8.c` is now the last line of jobB-files.txt (52 lines).

## heldgroup (its own commit)
`const char c = m[2]; (void)c; CERASTES_CHECK(c == 'd');` on L16, header sentence with the measurements, expect line
unchanged. A correction to my report 2: the plain `char c` I recommended draws `set_but_not_used` in C++20, which the
harness rejects; my measuring script printed only error lines and hid it (the first c2 run showed it). The `const`
form draws no warning and its `.vpr` is byte-identical to the measured variant's in both modes, so the times stand [R].
Files of the commit: the new tests/long/... file and the removed tests/memory/negative/... one.

## Job C: 5 more pins (22 files now, `jobC-files.txt`), none run
`__LINE__` single use (L11); `-DC=u'a'` reached by an `#if` (error at the `#if` line); (f) `#if CAT(u, 'a') - 98 > 0`
with its neighbour `source_system_paste_in_condition.c` (`UINT64_MAX`, `SIZE_MAX`, `UINT64_C(1)`, and a program's paste
no `#if` reaches); (f) the assertion formed by a paste (il-analyst-679b/hole/h1.c). (c), (d) through a verified file's
macro stay at the `#define`. No system-header macro pin (I know none that holds such a constant).

`--check-headers` on tests/scalar, tests/annotations, tests/long and the verifying examples: 2899 of 2899 ok [R].
`check_doc_examples.py` now passes (30 pages, 0 problems).
