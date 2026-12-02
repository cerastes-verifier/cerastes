# lint-owner report 6 (phase B again: report 2's proofs on j2's outputs at lint42) -- lint-owner-3, 2026-12-01

LINT UNDER PROOF: refs/tmp/e1e2f-lint42 (lane lint, `git status --short` empty, md5 of scripts/lint_viper.py in the lane and on the Mac `e827f39f20f5797777c03c1444dcbf39`, unchanged for every run below). Corpora and sets as in report 4 (j2-regen 7643, j2-vir 3644; wit-vir 738, wit-regen 1449, the 24 two-type files). Ran 23:11-23:50 UTC, lane lint, 32 jobs, one run at a time. Logs: build/m4.5e1e2f/lint-owner/data/B/ (lint39's report-4 logs are saved in data/B39/).

## 0. Result
0 regressions in every battery, 0 real files newly refused, the plain lint clean on all 11,287 files, the self-tests green. What moved against report 4 (lint39), and why, is in section 4: only what findings 1 and 2 are meant to move.

## 1. Self-tests (ran, 147 s): test_lint_viper.py 1477 OK, test_lint_mutate.py 33 OK, test_lintcmp.py 12 OK.

## 2. lintcmp
**j2-regen + j2-vir (base 8ae0d0f2 against lint42):** 11,287 files, **0 newly refused**, 0 new lines, 80 gone lines in 16 files = the same 80 as at j1 and at lint39 (the base's three refusals of the two-type global unit); 12 regeneration and 4 VIR files newly clean. Nothing moved against report 4.
**The twelve stale corpora:** 49,652 files, **0 gone lines, 0 files newly clean**. Newly refused 6,048 files / 45,532 lines (lint39: 6,017 / 44,350): per corpus regen 384 (1838 lines), vir 389 (1009), E1 147 (780), E2a 193 (830), E3a 943 (7943), E3b 1045 (14023), S4 670 (14637), S5 545 (1462), audit-L3 408 (1149), C4 422 (1066), A1 459 (1276), A2 443 (1290). **All 45,532 lines carry the one message** ("the rows of X in M are read under a structure type's table, and no type witness entry names X"; counted 45,532 of 45,532). The +31 files and +1,182 lines are finding 2's extension: these pre-witness texts have no entries, and the ablation now also perturbs `alloc_arr_struct_*`/`zero_arr_struct_*`, so more groups "read a table" and need an entry. They are refusals only (nothing newly clean).
**The plain lint over j2:** 7643 + 3644 files, **0 problem lines** (19 s).

## 3. lint_mutate --base (ran; R1 5 min, R2b 1.5 min, R3b 14 min; controls R1c/R2c on report 2's own directories)
**R1** (738 witnessed j2-vir files, trusted, all classes, cap 30, seed 1, by-kind): "lint_mutate: regressions 0, clean mutants of expected classes 1760" (157 + 837 + 766; lint39: 1790; exit status 1 with my `--expect-refused` list because the clean witness mutants are those of groups that read no table, admission 1; lint39: 1790).
| class | mutants | clean(new) | refused@line | clean(base) | regressions | lint39 clean(new) |
|---|---|---|---|---|---|---|
| ensures-false | 9038 | 1015 | 1675 | 1015 | 0 | 1015 |
| row-dropped | 9950 | 1813 | 0 | 1806 | 0 | 1813 |
| row-doubled | 9950 | 981 | 272 | 981 | 0 | 981 |
| count-restated | 1692 | 71 | 675 | 74 | 0 | 71 |
| clause-regrouped | 6221 | 764 | 2090 | 764 | 0 | 764 |
| clause-regrouped-equiv (control) | 1700 | 1580 | 0 | 1560 | 0 | 1580 |
| witness-entry-renamed | 280 | 157 | 9 | 272 | 0 | 157 |
| witness-type-bogus | 1788 | **837** | 0 | 1780 | 0 | 852 |
| witness-ref-bogus | 1788 | 0 | 1788 | 1780 | 0 | 0 |
| witness-entry-dropped | 360 | 125 | 0 | 352 | 0 | 125 |
| witness-entry-doubled | 1788 | 0 | 1788 | 1780 | 0 | 0 |
| witness-comment-dropped | 1607 | **766** | 4 | 1603 | 0 | 781 |
| witness-added-head | 952 | 0 | 952 | 936 | 0 | 0 |
| witness-added-formal | 397 | **397** | 0 | 397 | 0 | 396 |
By kind (unchanged from lint39): `program_start` count-restated 0 of 718, ensures-false 0 of 1843, row-doubled 0 of 1812, row-dropped 0 of 1815; `f_` count-restated 71 of 578; clause-regrouped `alloc_struct_*` 561 of 2265, `copy_arr_*` 203 of 203 (the regrouping weakness: open, S9's), `f_`/`program_start` 0.
**R2b** (contracts, count-restated + loaded-restated, cap 12, seed 2, 2,187 files): count-restated 7681 / 1708 clean / 4663 refused / base 1733 / 0 regressions; loaded-restated 728 / 294 / 434 / 294 / 0 — identical to lint39's table.
**R3b** (24 two-type files, all classes, both scopes, uncapped): 0 regressions in every class and scope; the tables equal lint39's (and report 2's) except one informational row: witness-added-formal 12 mutants, **12 clean** (11), `program_start` 4 of 4 (3 of 4). The must-not-move figures of the brief: **`program_start` count-restated 0 of 238, ensures-false 0 of 430** (row-doubled 0 of 430, row-dropped 0 of 430) in both scopes; count-restated `f_` 3 of 36 (trusted), 15 of 550 (contracts); witness-entry-renamed 2 of 59, bogus 1 of 58, dropped 1 of 50, comment-dropped 0 of 33, ref-bogus 0, doubled 0, witness-added-head 0 of 96. Both runs end "regressions 0, clean mutants of expected classes 3": the same three witness mutants of `e1e2w_globals_mixed`'s `GB_gc__0` (a cell-only structure whose group reads no table, admission 1).
**Why the numbers moved (R1, R3b), proved by the controls and a mutant diff:**
- witness-type-bogus 852 -> 837 and witness-comment-dropped 781 -> 766: **15 clean mutants of each are refused now, 30 in all, and no other clean mutant changed** (diff of the two runs' `--out` tables on report 2's own directories, R1c against report 2's bat1.tsv: 30 clean mutants gone, 0 newly clean among these classes). They are mutants of units that have a LOCAL ARRAY OF STRUCTURES beside the witnessed formal (e1e2e_sarr_copy_element_into_a_pointer_place*, e1e2e_srange_call_local_array*, e1e2e_srange_pair_*, ...: the shape of the audit's y1): finding 2.
- witness-added-formal 396 -> 397 (R1) and 3 -> 4 on `program_start` (R3b): informational class (an entry added for a pointer-to-scalar or pointer-to-pointer formal, admitted; it can only narrow). One mutant was refused by lint39 because the added entry made the group "load" a pointer through a row that only states its initial value; finding 1 removes that refusal. base_clean is 397 of 397 too: no regression.
- The control runs R1c and R2c (the same commands on report 2's directories, same seeded samples) reproduce report 2 EXACTLY except: count-restated 1688 (the tool fix, as in report 4), the two witness classes above (-15 each) and witness-added-formal 395 of 395 (+1). R2c equals report 2's R2b table exactly.
- Everything else (ensures-false, row-dropped, row-doubled, count-restated, regroupings, renamed, dropped, doubled, ref-bogus, added-head, R2b): unchanged from lint39.

## 4. What I did not run
The 181 unopened clean witness mutants of report 2 (audit round LW has taken them: the audit's report), the witness classes and regroupings on the 1,449 regeneration files, as before. The two-edit battery of the audit (`twoedit.py`, 4 holes on y1 before the fix) was not rerun by me: the y1 mutants M0, M1 and M2 are pinned as tests (report 5) and the 30 witness mutants above are the corpus-level check; the auditor can rerun it on lint42.

## 5. Disclosure
Scratch copies of the j2 sets and of lint39 (build/e1e2f-lint39) are in the lane's build/. Nothing of mine runs now.
