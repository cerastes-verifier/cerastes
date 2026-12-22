# test-mutator-679 (M4.6 session 11): the pins of question 679, and three test-only CI fixes (681, 682)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s11`), then the RULE: decision 0074 item 18's session 11 paragraphs
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`, "**The rule for them**", uncommitted draft), `tests/README.md` (the
grammar), `$S/il-analyst-679-report-1.md` (H1 to H4). Role `test-mutator-679`: reports `$S/test-mutator-679-report-<k>.md`,
state `$S/test-mutator-679-state.md`, scratch `$S/test-mutator-679/`. **You own `tests/`, the doc examples
(`doc/modules/ROOT/examples`), `scripts/run_tests.py`, `scripts/test_run_tests.py`.** Machine share: 3 verifier runs; one
`run_tests.py` runner, only when I say so.

**Job A (commit 1, test-only; do it first).**
1. Question 681 (a): `git mv`-free move (plain `mv`; I stage it) of `tests/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c`
   to `tests/long/memory/negative/`, `// timeout: 900`, a header sentence saying why, as `8099ef4c` did for
   `heap_loop_param_atoms_write_under_reads.c` (`git show 8099ef4c -- tests`); the `// expect: error check @ L16` line stays valid (the
   header must keep the line numbers or the expect's number moves with the file: say which; invariant 1: the marked line stays the
   same line of code). Fix every `twin:` and other reference to the old path.
2. Question 682 (a), the same for `tests/memory/negative/insertion_sort_array_wrong.c` (it timed out at 300 s on two Ubuntu jobs of the nightly
   50848546754 and once before).
3. Question 682 (a): in `tests/long/memory/merge_sort_array.c` and its negatives `merge_sort_array_{flip,wrong,leak}.c`, rename the C function
   `mergesort` (macOS's `<stdlib.h>` appears to declare another `mergesort`: in C23 the front end refuses the file there, nightly after nightly) to
   `merge_sort`, all uses, on the same lines and with no other change; check that no other test defines a name that BSD/macOS headers it
   includes declare (`heapsort`, `mergesort`, `strlcpy`, `reallocf`, `radixsort`, ...: a grep over `tests/` and the doc examples, reported only).
   Do the merge sort files' `expect:` lines hold line numbers? They must not change.
4. `python3 scripts/run_tests.py --check-headers` must pass. Then tell me (report 1): I give the word for one run of the six files with `--long`.

**Job B (commit 2, the pins of question 679).** Write them now against the record, before the build exists (pre-registered: the `Pre-registered from`
line names the record and the probe). New tag: `rejected cerastes-ambiguous_source_text @ L<n>`. Each must-fail has a must-verify neighbour that shows the
refusal is not blanket. Names flat and descriptive (`source_...`). Areas: `tests/scalar/` and `tests/scalar/negative/`. Wanted:
- (1): a digit separator in a skipped group before a comment opener (A3's `q07v_value.c`: a wrong program with no macro; `.c` and `.cpp`); neighbours:
  `1'000'000` and `1'0 /* closed */` in a skipped group. The listed limit: `1'000; /* a comment` over two lines in live text (refused).
- (1): `#include <a//b> /*` in a skipped group (`q02_skipped_include.c`) and `<a'b> /*`; neighbour: `#include <stddef.h> /* a comment over two lines */`.
- (1): `#warning ... /*` (`w1b_warning.c`), `#pragma mark ... /*`, C++ `#warning ... R"(`; neighbour: `#warning` (or `#pragma mark`) with a closed comment, if a
  `#warning` can stand in a must-verify test (see how the harness treats front-end warnings; otherwise in a skipped group).
- (2): a quoted header name with a backslash, in a skipped group (no file with a backslash in its name in the repository: a Windows checkout cannot hold it).
  The live case (two files `a\` and `a\"b`) as a case of `scripts/test_run_tests.py` in a temporary directory, beside the `preprocessor_scan_incomplete` cases there.
- (3): a lone carriage return (`cr2_nomacro.c`), a null character before `#embed` (and in a comment, if cheap); neighbour: a file with CR LF line ends (must verify).
  **`.gitattributes` says `* text=auto eol=lf`:** tell me the exact paths of every file that holds a CR or a NUL; I add `-text` lines (I own that file). Until then
  check the bytes with `xxd`.
- (4): (a) `×1'0 /* '` (H1), (b) `#include×<a//b> /*` in a skipped group (H2) and `#pragma mark×`, (c) `'a'R"(` (H3, C++), (d) `#warning R""(` (H4, C++);
  neighbours: a program with an identifier outside ASCII (`größe`) if cerastes takes one at all (say what it does today with `$S/frozen/base`), an ordinary raw string after a
  string literal with a blank between (C++). (4) on a command-line body (`// args:`/the harness's `-D` key, as `config_read_command_line_unreadable_body.c`): `@ none`.
- (5): `×__OPTIMIZE__` (`config_macro_read`), `×__COUNTER__` (`preprocessor_state_change`) and the piece form `CAT(×__OPTI, MIZE__)`, each inside a skipped group so that no
  file with an odd name is needed; the listed limit `éunix` (refused).
One error, one line, one cause each. `native-ok`, modes as `tests/README.md` asks. Then every table of the harness that lists tags or files
(`scripts/test_run_tests.py`: for instance `STDIN_ONLY_TAGS`, the tag lists), `tests/README.md` if it lists tags or areas. Report 2 when written;
wait for my word for the run on the frozen build (`python3 $S/tools/wrap_run_tests.py $S/frozen/c<k> <files>`).
If the front end refuses one of these texts first (an EDG error), say so and pick a neighbouring text that reaches the scan.
