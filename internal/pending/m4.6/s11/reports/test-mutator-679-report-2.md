# test-mutator-679 report 2 (M4.6 session 11): the heldgroup diagnosis, Job B and Job C

## 1b. The run of the five files (frozen/base, -j 2, load 14 to 34) [R: test-mutator-679/run_a.log]
heldgroup...wrong.c 943 s: c23 PASS, c++20 did not finish in 900 s. insertion_sort_array_wrong.c 183 s PASS both.
merge_sort_array.c 241 s PASS both (native-ok too). merge_sort_array_flip.c 182 s PASS. merge_sort_array_wrong.c
153 s PASS. (Seconds are per file, both modes at once.)

## 2. Diagnosis of heldgroup_lend_strcpy_into_range_param_wrong.c (05:00Z to 05:19Z; at most 2 verifier runs at once)
Outcome: the Viper is not the cause; z3's search on the failing check is UNSTABLE, and a one-line variant was stable.
1. The `.vpr` of the old path (base/vpr) and of the new path are byte-identical in both modes; the `.map` files differ
   only in the path column [R]. So the time cannot depend on the file's text or place.
2. Direct Silicon on that c++20 `.vpr`, all 16 CPUs, load 7 to 9: 12, 12, 9 s; with 1, 3, 4, 16 parallel verifiers
   13, 12, 11, 14 s; c23 11 s [R]. Held to 3 CPUs (`taskset -c 0,1,2`): not finished in 200 s; to 1 CPU: 31 s [R].
   `cerastes verify` of the original held to 3 CPUs, limit 60 s: 3 of 15 repeated runs did not finish (and one earlier
   run with limit 90 s), the others 11 to 21 s [R]. So it depends on the run (timing of the machine), not on the text
   and not on the verifier count. That z3's wall-clock soft timeouts are what changes the path is my inference [I].
3. Variants (frozen/base, one `check` error at L16 in every finished run) [R: test-mutator-679/diag/*.log]:
   | variant | change | c++20 | c23 | times |
   |---|---|---|---|---|
   | v_local (recommended) | L16 `char c = m[2]; CERASTES_CHECK(c == 'd');` | 15/15 (12 of them on 3 CPUs) | 6/6 | 9-19 s |
   | v_no_n | `void f(char *m)`, `owns_range(m, 4)` | 14/14 (11 on 3 CPUs) | 6/6 | 9-16 s |
   | v_n_is_4 (`n == 4 &&`), v_n_bounded (`n <= 8`) | requires | screened once or twice, finished | not run | 12-14 s |
   | original | - | 22 finished, 6 not (all 6 on 3 CPUs or at load 31) | 3 finished | |
   At a failure rate like the original's on 3 CPUs (about 1 in 4), 12 successes in a row have a chance of about 3%:
   good evidence, not proof.
   v_local changes only L16 (same line, same category, same strcpy call and contract, so question 668's shape stays).
   The ready file, header sentence added, `expect: error check @ L16` unchanged, NOT put in place:
   `test-mutator-679/diag/proposed/heldgroup_lend_strcpy_into_range_param_wrong.c` (replaces the file in tests/long/).
   Your decision. With v_local the test takes 9 to 19 s, so it could also stay in tests/memory/negative/ without a
   timeout; question 681's answer (move to long) argues for keeping the move.
   The positive (check `== 'c'`, default tier) finished once per mode on 3 CPUs (11, 12 s); I did not repeat it.
   No process of mine is left.

## Job B (commit 2): written; 48 scalar files (37 must-fail, 11 must-verify), the doc example, self-tests
List: `test-mutator-679/jobB-files.txt`. Also `.gitattributes` is yours (checked: the four byte files are `-text`).
- Your two refused neighbours are fixed (no backslash or `/*` in a comment on a floor line). The kept listed-limit pin
  is `negative/source_include_backslash_in_line_comment.c`.
- New since your drafts: `negative/source_command_line_letter_outside_ascii.c` (`-DX=ê`, dd.c, `@ none`) with
  `source_command_line_literal_outside_ascii.c` (`-DS="é"`, `-DC=L'é'`; the native compile gets no -D, so `#ifndef C`).
- `config_read_command_line_paste_gate_utf8.c`: untouched (question 684).
- scripts/test_run_tests.py: `AmbiguousSourceTextTests` (the live two-header case, a byte that is not UTF-8, their clean
  neighbours, a closed comment on a live `#warning`), `SourceBytesOfTestFilesTests` (CR LF, lone CR, NUL; 4 pass now).
  On frozen/base the refusal cases fail and the clean ones pass, as expected. NOT run on c2 or on the current build.
- Checked against c2 by edg-backend (their report 1): all `source_*` of that time gave their tag and line except your
  two. NOT run on c2 since: the three files named above, the two fixed neighbours, warnings and native-ok of all.

## Job C (commit 3): written, never run (no build has the rule)
List: `test-mutator-679/jobC-files.txt` (17 files: 12 must-fail, 5 must-verify, the `__VA_OPT__` pair among them as
tests/annotations/pp_va_opt_comma.c and negative/pp_va_opt_comma_precondition.c, `precondition @ L21`).
**The two re-expected files are NOT in the tree: my instructions forbid me to change an existing test's expect line.**
They are ready (bodies byte-equal to today's, headers parse) under `test-mutator-679/reexpect/`. The pair: both live in
negative/ under their old names, both `twin: tests/annotations/pp_va_opt_comma.c`, `@ L15`. To apply, from W:
    R=build/m4.6/s11/test-mutator-679/reexpect/tests/annotations/negative
    cp $R/pp_gnu_comma_paste.c $R/pp_gnu_comma_paste_precondition.c tests/annotations/negative/
    rm tests/annotations/pp_gnu_comma_paste.c
Guesses to confirm at the first run (question 160):
- (b): I pin `__LINE__` only in the record's two shapes (multi-line call L14, after splices L13), which hold whether the
  build refuses every written `__LINE__` or only those. The record's sentence can be read both ways: say which.
- (c), (d) through a macro: I put the line at the `#define` that holds the constant, not at the `#if`.
- (e): the prefixed-literal pin expects one `frontend-warning wide_string_not_allowed` (tag read from the front end's
  source, not probed; its plain `pop_macro` after an ignored push may print another). The plain
  `push_macro("N")` neighbour is assumed to verify today (not probed).

## Other
- `python3 scripts/run_tests.py --check-headers tests/scalar tests/annotations doc/.../verifying`: 2855 of 2855 ok [R].
- Native values (gcc-16, clang-21) of the wrong programs agree with their headers [R]; `COUNT()` is 2 for gcc and clang
  C23, 1 for clang++ C++20 (the header says so).
- `python3 scripts/check_doc_examples.py` FAILS on the page (not mine): verifying.adoc L1410 and L1416 write
  `pass:[C++20]`; the check accepts only `pass:[C++]20`.
