# lint-owner report 4 (Part W, phase B: report 2's proofs rerun on j2's outputs at lint39) -- lint-owner-3, 2026-12-01

LINT UNDER PROOF: refs/tmp/e1e2f-lint39 in lane lint (`git status --short` empty before the runs; checked), scripts/lint_viper.py md5 `bd13cec919da3327ae1121b40640c9a5` (the md5 in the lane, unchanged for every run below; I edited nothing after lint39). j2 = refs/tmp/e1e2f-j2 (14953034). Corpora: build/e1e2f-j2-regen (7643 .vpr, `lint_two_types_atoms_one_call` in place of `_atoms_call`), build/e1e2f-j2-vir (3644 .vpr).
All runs: lane lint container, window table (32 jobs), one run at a time, 21:59-22:43 UTC (nothing ran after 22:43; checked). "ran" = ran. Logs: build/m4.5e1e2f/lint-owner/data/B/*.log, scripts run_phaseB.sh and run_controls.sh next to them.

## 0. Result
Every proof of report 2 holds on j2 at lint39, with the same numbers where the population is the same. 0 regressions in every battery. 0 real files newly refused. The plain lint over j2 is clean on all 11,287 files. No number of a hole moved; the numbers that differ from report 2's tables differ for one reason each, shown below (path-seeded sampling, one more file, a tool fix), and the two control runs on report 2's own directories reproduce report 2's tables exactly.

## 1. The three self-tests (ran, 144 s together)
test_lint_viper.py 1471 tests OK; test_lint_mutate.py 33 OK; test_lintcmp.py 12 OK.

## 2. lintcmp, base lint 8ae0d0f2 (build/e1e2f-lint-base) against lint39
**j2-regen + j2-vir (30 s):**
| corpus | files | base problem lines | new | new-not-in-base | gone | files newly refused | files newly clean |
|---|---|---|---|---|---|---|---|
| e1e2f-j2-regen | 7643 | 60 | 0 | 0 | 60 (guard 24, other 36) | **0** | 12 |
| e1e2f-j2-vir | 3644 | 20 | 0 | 0 | 20 (guard 8, other 12) | **0** | 4 |
| TOTAL | 11287 | | | 0 | 80 | **0** | 16 |
Every newly clean line explained (the same as j1's, report 2 section 3b): the 80 gone lines are in exactly 16 files and are the base's three refusals of the two-type global unit: 24 "the row group of an array global in `program_start`..." + 12 "the rows of this `program_start` group (receiver ``) are read by no table's run" + 12 "the length facts of the array of structures `GB_gq__0` are n..." + 12 "... `GB_gr__1` ...", per regeneration file 5 lines (12 files: the four `lint_two_types_atoms`/`_main` positives and the eight negatives `_atoms_one_call`, `_atoms_post`, `_main_check`, `_main_index`, both modes) and 5 per VIR file in `e1e2w_static_local_and_global`, `e1e2w_two_globals_a_then_b`, `_b_then_a`, `_two_globals_wrong_value_fail`. "guard 24 / 8" is the classifier's text heuristic on `==> (len(member(`; no guard, amount or kept-flag rule is involved (none was edited). What moved against j1 (report 2): **nothing** (60/20 base lines, 12/4 files newly clean, 80 gone, as before); the file list differs only by `_atoms_call` -> `_atoms_one_call` and the one new VIR file `e1e2w_by_value_structure_pointer_leaf`, which is clean under both lints.

**The twelve stale corpora (ran, 49,652 files, 10 minutes at 32 jobs):**
| corpus | files | base lines | new lines | files newly refused | gone | files newly clean |
|---|---|---|---|---|---|---|
| e1e2f-base/regen | 7631 | 0 | 1804 | 384 | 0 | 0 |
| e1e2f-base/vir | 3631 | 0 | 994 | 387 | 0 | 0 |
| e1e2e-lintcorpus/E1 | 3462 | 363 | 780 | 147 | 0 | 0 |
| E2a | 4140 | 321 | 830 | 193 | 0 | 0 |
| E3a | 4053 | 32 | 7049 | 933 | 0 | 0 |
| E3b | 4152 | 612 | 13880 | 1039 | 0 | 0 |
| S4 | 3837 | 224 | 14622 | 668 | 0 | 0 |
| S5 | 3623 | 8 | 1447 | 543 | 0 | 0 |
| audit-L3 | 3709 | 75 | 1134 | 406 | 0 | 0 |
| audit-C4 | 3703 | 1 | 1047 | 420 | 0 | 0 |
| audit-A1 | 3673 | 72 | 1259 | 456 | 0 | 0 |
| audit-A2 | 4038 | 63 | 1275 | 441 | 0 | 0 |
| TOTAL | 49652 | | | **6017** | **0** | **0** |
**Nothing newly clean (0 gone lines, 0 files).** The 6,017 newly refused files and 44,350 new lines equal report 2's; all 44,350 lines carry one message ("the rows of X in M are read under a structure type's table, and no type witness entry names X"; counted: 44,350 of 44,350). These texts predate the witness; this says nothing about real files.

## 3. The plain lint over j2 (ran, lintcmp with the lint as its only judge; 29 s)
build/e1e2f-j2-regen: 7643 files, **0 problem lines**; build/e1e2f-j2-vir: 3644 files, **0 problem lines**; total 11,287 files, 0 problems (no file is refused on purpose any more: the base's 80 lines on the two-type unit are what lint34 and lint39 admit by reading each group under its own type). Report 2's same count at j1: 11,286 files, 0.

## 4. lint_mutate --base build/e1e2f-lint-base (ran; jobs 32; R1 4.5 min, R2b 1.5 min, R3b about 15 min)
Corpora: `j2sets/wit-vir` = the 738 j2-vir files that carry a witness (report 2's 737 plus `e1e2w_by_value_structure_pointer_leaf`; the 737 are byte-identical to report 2's `e1e2f-wit-vir`, checked by md5), `j2sets/wit-regen` = the 1449 witnessed regeneration files (identical to report 2's but the 4 files of `lint_two_types_atoms_call` -> `_atoms_one_call`, checked by md5), `j2sets/twotype/{vir,regen,regen_neg}` = the 12 `e1e2w_*` units + the 4 positive + 8 negative `lint_two_types_*` files (`_atoms_one_call` replaces `_atoms_call`).
**Why numbers differ from report 2's R1 and R2b, and what proves it:** `lint_mutate` seeds its per-file sample with `{seed}:{path}:{class}`, and a capped class (`--max-per-class`) samples 30 (R1) or 12 (R2b) mutants per file. The j2 corpora live under another directory name, so the sampled mutants are different ones; the one extra file adds its own. CONTROL RUNS (R1c, R2c): the same commands on report 2's own directories (build/e1e2f-wit-vir, build/e1e2f-wit-regen: same paths, same seeded samples) at lint39 reproduce report 2's tables EXACTLY: every class's mutants, clean(new), refused, clean(base), regressions, in R1 (count-restated 1688, 70, 672, 72: report 2's R1b figures, the tool fix; R1's old 1955 was the pre-fix tool) and in R2b (7677/1671/4729/1700, 728/306/422/306). So lint39's change (the bound-local reader) moves no number of these batteries.

**R1 (trusted, all classes, cap 30, seed 1, --by-kind) on j2:** 738 files, 738 clean. "lint_mutate: regressions 0, clean mutants of expected classes 1790" (exit status 1 with my `--expect-refused` list; the clean witness mutants are those of groups that read no table, admission 1; same figure as report 2).
| class | mutants | clean(new) | refused@line | clean(base) | regressions | report 2 R1 (mutants / clean(new) / clean(base)) |
|---|---|---|---|---|---|---|
| ensures-false | 9038 | 1015 | 1675 | 1015 | 0 | 9024 / 1017 / 1017 |
| row-dropped | 9950 | 1813 | 0 | 1806 | 0 | 9933 / 1782 / 1774 |
| row-doubled | 9950 | 981 | 272 | 981 | 0 | 9933 / 961 / 961 |
| count-restated | 1692 | 71 | 675 | 74 | 0 | 1688 / 70 / 72 (R1b) |
| clause-regrouped | 6221 | 764 | 2090 | 764 | 0 | 6215 / 753 / 753 |
| clause-regrouped-equiv (control) | 1700 | 1580 | 0 | 1560 | 0 | 1696 / 1576 / 1556 |
| witness-entry-renamed | 280 | 157 | 9 | 272 | 0 | 279 / 157 / 271 |
| witness-type-bogus | 1788 | 852 | 0 | 1780 | 0 | 1787 / 852 / 1779 |
| witness-ref-bogus | 1788 | 0 | 1788 | 1780 | 0 | 1787 / 0 / 1779 |
| witness-entry-dropped | 360 | 125 | 0 | 352 | 0 | 360 / 125 / 352 |
| witness-entry-doubled | 1788 | 0 | 1788 | 1780 | 0 | 1787 / 0 / 1779 |
| witness-comment-dropped | 1607 | 781 | 4 | 1603 | 0 | 1606 / 781 / 1602 |
| witness-added-head | 952 | 0 | 952 | 936 | 0 | 948 / 0 / 932 |
| witness-added-formal | 397 | 396 | 0 | 397 | 0 | 395 / 394 / 395 |
(The loaded-restated class has no row in R1 here or in R1c: report 2's R1 row of 6 mutants / 0 clean came from the pre-fix tool, which counted offsets as counts.) The +1 file adds a few mutants to each witness class (+1 each) and the witness classes' clean counts do not move (157, 852, 125, 0, 781, 0, 0); the small moves of the capped classes are the path-seeded samples.
By kind (R1 on j2; R1c, report 2's directory, in brackets): `program_start` count-restated 0 of 718 clean (0 of 718); `f_` count-restated 71 of 578 (70 of 574); ensures-false `f_` 1015 of 1320 (1017 of 1321), `alloc_struct_*` 0 of 4254 (0 of 4235), `program_start` 0 of 1843 (0 of 1848); row-doubled `alloc_struct_*` 0 of 4069 (0 of 4063), `program_start` 0 of 1812 (0 of 1814); row-dropped `alloc_struct_*` 561 of 4075 (565 of 4090: the redundant rows, same under the base); **clause-regrouped `alloc_struct_*` 561 of 2265 (553 of 2254), `copy_arr_*` 203 of 203 (200 of 200), 0 clean in `f_`, `program_start`, `alloc_arr_struct`, `zero_arr_struct`** (the regrouping weakness is OPEN and untouched: S9's). Rows the battery cannot read: 81 (the clauses of `function pf_*`; the tool mutates methods only).

**R2b (contracts scope, count-restated + loaded-restated, cap 12, seed 2) on j2:** 2187 files, all clean.
| class | mutants | clean(new) | refused@line | clean(base) | regressions | report 2 R2b |
|---|---|---|---|---|---|---|
| count-restated | 7681 | 1708 | 4663 | 1733 | 0 | 7677 / 1671 / 4729 / 1700 |
| loaded-restated | 728 | 294 | 434 | 294 | 0 | 728 / 306 / 422 / 306 |
By kind: count-restated `program_start` 914 mutants, 0 clean (report 2: 0); `f_` 6473 mutants, 1708 clean. The clean counts differ from report 2's because the sampled mutants differ (path seed), as R2c proves (identical tables on report 2's directories). The clean count-restated mutants are still the restatements to 1 and the local/scalar-array/heap-view shapes of report 2's admission 6; I did not open them one by one again (not run).

**R3b (the two-type files, all classes, both scopes, uncapped) on j2:** 24 files, all clean under the new lint; the class tables are **byte-identical to report 2's** under both scopes (diffed after the path names), although the `atoms_call` pair was replaced by `atoms_one_call`.
trusted: ensures-false 852/81, row-dropped 953/219, row-doubled 953/107, count-restated 274/3 (`f_` 3 of 36, `program_start` 0 of 238), clause-regrouped 556/0, witness-entry-renamed 59/2, witness-type-bogus 58/1, witness-ref-bogus 58/0, witness-entry-dropped 50/1, witness-entry-doubled 58/0, witness-comment-dropped 33/0, loaded-restated 8/2, witness-added-head 96/0, witness-added-formal 12/11 (mutants/clean(new)); contracts: count-restated `f_` 15 of 550, `program_start` 0 of 238, the same witness rows. 0 regressions in every class and scope. Both runs end "lint_mutate: regressions 0, clean mutants of expected classes 3": the clean witness mutants are, by name, `e1e2w_globals_mixed`'s `GB_gc__0` (a cell-only structure whose group reads no table: renamed to struct_0_A, renamed to struct_1_B, given a bogus type: admission 1). Every clean count-restated mutant is a count restated as 1 (admission 6). No count rose against report 2.

## 5. Which numbers moved, in one list
- lintcmp j1 -> j2: none (60/20/80; 12 and 4 files newly clean; 0 newly refused). Stale corpora: none (6017 files, 44,350 lines, 0 gone). Plain lint: 11,286 -> 11,287 files, 0 -> 0.
- R3b: none (byte-identical tables).
- R1, R2b: small moves in the capped classes (listed above) from the path-seeded sample and +1 file; R1c/R2c on report 2's directories reproduce report 2 exactly, so lint39's change moves nothing.
- Self-tests: 1465 -> 1471 (phase A's six tests).

## 6. What I did not run, and open points
- Not run: the 181 unopened clean witness mutants (audit round LW's list, unchanged); the witness classes, ensures-false, row-dropped, row-doubled and regroupings on the 1,449 witnessed REGENERATION files (as in report 2: R2b has count-restated and loaded-restated only there; the 24 two-type files had all classes).
- Admissions of report 2 section 5 stand as written, except 3 (the bound-local union), which phase A narrowed (report 3 section 4) and whose pointer-form residue is OPEN: the rows over a bound local that start at `offset_of(t)` are not tied to the root's type's count (real text: e1e2f_nested_member_counts, 2 -> 4 clean), question for the orchestrator in report 3.
- Disclosure: scratch copies of the three corpora were made in the lane's build/ (e1e2f-j2sets); nothing runs now.
