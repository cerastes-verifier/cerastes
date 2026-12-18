# lint-owner-h2 report 1 (M4.6 session 6): Re-read HL's B1, B2, SF2, SF3

Outcome: B1, B2, SF2 and SF3 are fixed in `scripts/lint_viper.py` and `scripts/lint_mutate.py`, with twins. Every HL exhibit of B1 and B2 is refused. All real corpora are clean and all test suites pass. Marks: [R] = read or run this session (command or file given), [I] = inferred.

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, S = W/build/m4.6/s6, H = S/lint-owner-h2. Files changed: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`. Nothing else. No test, tests/ expect line, golden file or src/ file was touched.

## 1. What changed in `scripts/lint_viper.py`

B1 [R]. `array_view_problem` still compares through `norm_viper` (it needs the normalized text to read the element suffix and for its messages), and now ALSO compares as written:
- the first clause (`ensures WF(res)` of a counted view, `requires WF(p_ptr__0)` of a free view) against `_view_wf(root)`, whitespace aside;
- every conjunct of the block part (`_flatten_and` raw atoms, each `_strip_wrap`ped, whitespace removed) against the emitter's own text of the prefix atoms and of the rows.
`_array_view_rows` now writes the emitter's text: `((0 <= k) && (k < N)) ==> BODY` (the old text had no pair around the antecedent; it only compared equal through `norm_viper`), a negative bound as `(-128)`, a non-negative one as `0`, and the range as `(D ==> ((LO <= V) && (V <= HI)))`; the zero row has the same antecedent. This is the "compare with the emitter's own grouping" option of the brief; it covers the character views, the int views (counted `malloc`, `calloc` and the whole-block `free`, all element suffixes) and the first clause. The `re.fullmatch` at the old 4921 only reads the suffix; the strict conjunct comparison after it is what refuses a regrouped row, so it is not changed. A new message says what is wrong ("... not written with the emitter's own grouping ...", "... first clause is not the pointer's well-formedness as the emitter writes it").

B2 [R]. A counted `malloc` view's reason is now read like a `calloc` view's: exactly one `typed view:` clause, ending the reason, either the encoder's text `; typed view: an array of <T> (<N> bytes each), a count n of them, decisions 0047 and 0065 item 16` (plus `, record 0075 item 16` iff the element is a character, and N = the element's size: `ARRAY_VIEW_BYTES`) or the self-test's ``; typed view: an array of `<T>` of n elements, record 0065 item 16``, with `<T>` in `ARRAY_VIEW_TYPE_NAMES[suffix]` (`long long` is in the `long` set). The old "every element zero" message stays first. New tables: `ARRAY_VIEW_MALLOC_TAIL_RES`, `ARRAY_VIEW_BYTES`. The calloc view keeps its own tails (unchanged; it already tied the type name).

SF2 [R]. New `lit_empty_if_problem` (called from the R5 line loop beside `lit_body_line_problem`): `if (t__<j> == LIT_<k>()) { }` is accepted only for a temporary `t__<j>` named `t__` + digits, only when the lines directly above it are `if (t__<j> == ...) { }` ground terms of the same temporary (none a copy of another, none a copy of this line) ending in the call `t__<j> := <method of the file>(...)`. Another identifier, a copy, a line with no call above, a statement between the call and the ground terms, and a call replaced by a plain assignment are refused. The real file (`heap_char_strcpy_into`, 2 ground terms after the call) stays clean.

Comment: the header comment of the array-view rules records B1/B2 (lint_viper.py just above `ARRAY_VIEW_ZERO_SUFFIXES`).

## 2. Exhibits (HL's own files, `/tmp/claude-1000/s/148884288000/scratchpad/hl/atk*/`)

Run one at a time: `$H/run.sh <files>` (CERASTES_JOBS=1); full output `$H/exhibits-final.out` [R]. 77 files: 66 refused, 11 accepted. The 11 accepted are the controls and one pre-existing non-case:
- controls (accepted, as intended): C0, C0i, C0m, C0n, C0s, C0u, C0r (the real files), C1x, C1rx, C3ix (a user's false `assert` in an unedited file: Silicon refuses it, the lint rightly accepts the file);
- E6 `if (t__9 == null) { }`: HL's own statement is "already accepted ... no criterion met"; not a literal line, out of SF2's scope.
Refused now (all were accepted by the HL lint): B1: V1, V1x, V1r, V1rx, V2, V2b, V3, V3i, V3ix, V3m, V3mx, V5, V5i. B2: T1, T1b, T2b, T5, T5b, T5c, T6, T6b. SF2: E1 (both E1 files), E11. Everything HL listed as refused before is still refused (T2, T3, T3b, T4*, Z*, E2..E10).

## 3. Twins and mutation classes

`scripts/test_lint_viper.py`, new class `ArrayViewRegroupTests` (6 tests, in-process, the emitter's own files of `testdata/part_h` and `testdata/heap_views`) [R]:
- every quantified row of every counted `malloc`, counted `calloc` and whole-block `free` view of 7 files (char and int elements, encoder and self-test text), antecedent regrouped (V1, V1r, V3, V3m, V3i; more than 40 rows);
- the zero row's consequent regrouped both ways (V2, V2b);
- the first clause regrouped, counted and free (V5, V5i);
- every counted `malloc` view's reason: another element type, `int`/`long`, the free view's text, a second `typed view:` clause, a trailing word, a `calloc` claim, a wrong size, the record clause flipped, a character record on the self-test text (T1, T2b, T5, T5b, T5c, T6, T6b);
- SF2: a copy of the line, a statement between the call and the line, the line before the call, the call replaced, another variable, `null`, another temporary.
Run against the HL lint (a copy of its scripts in a temporary tree) 105 subtests of these fail, so the twins do not pass for the wrong reason; against this lint the 6 tests pass [R].

One existing unit test's FIXTURE helper changed (not an assertion): `ArrayViewTests.retype` (retypes the `int` fixtures to the other element suffixes) left the `malloc` reason naming `int` and wrote `(0)` for an unsigned lower bound where the emitter writes `0`; with B1/B2 the retyped text was refused. It now renames the reason's element and writes the emitter's `0`. `test_every_standard_integer_suffix_is_admitted_with_its_own_range` and `test_free_the_element_type_name_is_the_views_own` pass again with their assertions unchanged [R]. This is the one place where the HL fix changed something an earlier test said; the encoder's real unsigned views (`uchar`, and the hvpr corpus) are clean, so the strictness matches the emitter.

`scripts/lint_mutate.py`, SF3 [R]: seven new classes in `AV_CLASSES` (apart from the 11 `ch-*`, which keep their meaning; `CH_CLASSES` now ends before `av-ante-regrouped`): `av-ante-regrouped`, `av-conseq-regrouped`, `av-wf-regrouped` (any element type, malloc/calloc/free), `av-tag-type`, `av-tag-size`, `av-tag-record`, `av-tag-tail` (counted `malloc` view, any element). `test_lint_mutate.py`: new `AvClassTests` (4 tests; counts per file, only-parentheses-moved, the real lint refuses all, a blind lint does not).
Run over the 18 emitted/fixture files with maps: `lint_mutate.py --new scripts --scope trusted --classes <AV> --expect-refused <AV>`: 206 mutants, 0 clean [R] (`$H/` command above; 128 ante, 8 conseq, 40 wf, 12 type, 6 each size/record/tail). Against the HL lint the same run: 206 clean mutants, so every class is non-vacuous [R].

## 4. Corpora and suites (all with CERASTES_JOBS=1, the final code) [R]

- `lint_viper.py $S/h/vpr` (the regeneration directory): 12074 files clean ($H/hvpr.out);
- `lint_viper.py $S/il-analyst-h2/st6/*.vpr`: 4626 files clean ($H/st6.out);
- `lint_viper.py $S/c2/st/*.vpr`: 4588 files clean ($H/c2st.out);
- `test_lint_viper.py`: 2478 tests OK (2472 before + 6) ($H/tlv.log);
- `test_lint_mutate.py`: 83 tests OK (79 + 4) ($H/tlm.log);
- `test_viper_tokens.py` with `CERASTES_TOKEN_CORPUS=$S/h/vpr:$S/il-analyst-h2/st6`: 121 tests OK ($H/tvt.log). It ran before one comment-only edit of lint_viper.py (the header comment above `ARRAY_VIEW_ZERO_SUFFIXES`); the code is the same.
- `lintcmp.py --base <git archive of refs/tmp/m4.6-s6-hl> --new . scripts/testdata` (462 files): new-not-in-base 0, gone 0, newly refused files 0 ($H/lintcmp.out). Nothing is newly refused, including the new `part_h` fixtures.

## 5. Extent of the same weakness elsewhere (report only; nothing changed for it)

Method: `lint_mutate.py --classes clause-regrouped --scope trusted` (R1 `Q :: {T} (X && Y) ==> C` as `X && (Y ==> C)`, R3 `A ==> (B && C)` as `(A ==> B) && C`) over every `scripts/testdata` file that has a map (421 files, 411 clean under the lint): 2426 mutants, 373 accepted, 939 refused (the rest are not counted as refused at their own line) ($H/survey/regroup.out). Accepted mutants by method family [R]:

1. `alloc_struct_*` (trusted structure allocations): 204 accepted, all R1 on a TWO-binder row (`forall k: Int, j: Int :: {T} (((0 <= k) && (k < N)) && ((0 <= j) && (j < M))) ==> ROW` regrouped to `((0 <= k) && (k < N)) && (((0 <= j) && (j < M)) ==> ROW)`); example `$H/survey/corpus/lint_step/real_five_global_shapes_g2.vpr:41`, `part_e/matrix_member_alloc.vpr:36`. Sites: the array-leaf rows and matrix-member rows of `struct_allocation_problem` compare `norm_viper(renamed) != norm_viper(want)` (lint_viper.py about 1067 and 1126, before my line shifts). As an `ensures` of a trusted method, the regrouped row states `0 <= k && k < N` of every k and j: false, so it is the same shape of hole as B1 [I: not run through Silicon].
2. `copy_arr_<t>` (trusted array copy): 169 accepted, R1 on the one-binder rows of its `requires` and `ensures`. Cause [R]: `array_allocation_problem` compares the copy through `norm_viper` on purpose (`norm = norm_viper if copy else _exact`, lint_viper.py about 9191, comment "the copy's clauses stay compared as before"); its alloc and zero-fill siblings use `_exact`. The `ensures` rows (source flags kept) are assumptions.
3. One-cell views (`view_problem`, `f_malloc`/`f_calloc`/`f_free` of `int` and of structures, `vlibc_*`): the regrouped second clause is refused (R3 form: `((!(res == null)) ==> (A)) && (B)`: "its second clause is not `!(res == null) ==> ...`" for malloc_int, free_int, calloc_int, malloc_struct_two, free_struct_two, calloc_struct_two [R, `$H/probe1.py`]); BUT the first clause regrouped as HL's V5 (`((p == null) || (A)) && ((B) && (C))`) is ACCEPTED for malloc_int, free_int, calloc_int, vlibc_malloc_int, vlibc_free_int [R, `$H/probe2.py`]: lint_viper.py `expected_first` compare, about 4811 before my edit (`norm_viper(first) != norm_viper(expected_first)`). Same effect as V5: the offset facts hold of a null result; I found no use of it.
Not probed (time): prelude functions and `program_start`'s rows, and the other 55 sites of the form `norm_viper(X) != norm_viper(Y)` (grep list in `grep -n "norm_viper(.*) [!=]= norm_viper(" scripts/lint_viper.py`: 39 lines; plus `in`/`not in` sites). The R1/R3 generator reaches only quantified and `==>`-over-`&&` rows of bodiless methods, so a regrouped `||` or a bodied method is not covered by this survey.
Suggested fix for the next session: use `_exact` (whitespace only) or the `array_view_problem` pattern (raw conjunct compare after `_flatten_and`) at sites 1 to 3; the two survey families give 373 ready mutants to close.

## 6. Not done, decisions for the orchestrator

- No decision needed for B1/B2/SF2/SF3. The strictness of the row text means a future encoder change of the printed grouping of a view row fails the lint at once (intended; the regeneration corpus would show it).
- Do you want families 1 to 3 of section 5 fixed in this commit? They are the same hole (assumptions false for every k) in `alloc_struct` matrix/array-leaf rows, `copy_arr_<t>`, and the one-cell views' first clause (the last has no known use). I did not touch them (outside the brief).
- E6 (`if (t__9 == null) { }`) and the 62 "rows not read" of `lint_mutate` (rows present vs attributed to a method over the 18 files; pre-existing, not examined) are unchanged.

## 7. Process notes

- Concurrency: my share is 1. I ran the section-5 survey (one lint_mutate process, niced, ~5 minutes) while the test chain (one process) was running, so for about 5 minutes 2 single-threaded Python processes ran (no JVM: the lint's Silicon parse was not involved). Nothing else ran concurrently.
- The first chain run showed failures (`F`) in `test_lint_viper.py` early; I stopped it (`pkill` of the chain and its test), ran the suite once to list them (27 subtests, all the `retype` fixture above), fixed the helper and ran `test_lint_viper.py` and the three corpora again; the numbers above are from the second run. `test_lint_mutate.py` and `test_viper_tokens.py` ran once (first chain) and are not rerun.
- Processes I started are all finished (`ps` shows no lint, test or chain process). Scratch is under `$H` (corpus, survey/corpus copies of testdata, hl = git archive of refs/tmp/m4.6-s6-hl); nothing under `/tmp` except HL's own exhibits, which I only read. The `old/` copy used for the twin check was removed.
- Nothing was committed, staged or reset.
