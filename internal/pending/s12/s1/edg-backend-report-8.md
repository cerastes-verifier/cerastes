# edg-backend report 8 (briefing 6 steps 1-6, and new4)

## new4 (44c131e91bad = the join + q1020-m47, EDG c8a18a5c47; S/new4-wt, S/frozen/new4)
[R] Everything is byte-identical to new3's; no path normalization was needed (new4-wt/third_party/vlibc links to W's, and the maps name that).
- Self-test (S/new4/st): 10364 files identical; 5182 + 1571 cases, 0 problems.
- base3's test tree (S/new4/vpr, run from base3-wt as new3 was): 30497 files identical, 0 differ, 0 one-sided (19 vlibc fixtures from new4-wt).
- S12's 50 test files (S/new4/s12-tests): 201 files identical; 100 of 100 written, so the two new rules refuse nothing in them.
- The merge's test files: 22 of 22 written, 0 missing, no comparison (S/new4/merge-test-files.txt).
- In new4-wt: format.sh --check 156 files conform; --check-headers 12913 ok, 1 skipped.  Build warnings: EDG sources only.
- Not covered: the untracked tests/memory/loop_return_frame_place_list.c and negative/..._nulled.c (not in 44c131e9, left out as ordered).
- The proof carries to W only while git diff of src/, include/, third_party/ against 44c131e91bad is empty.
- The first regeneration run failed (rc 127, nice on a shell function) and was rerun (S/edg-backend/new4-regen.sh).

## Steps 1-6 (new3 = W at b86eb42329, EDG 23c58997bf; base3 = m4.7 f472e4b3) [all R]
1. Build: 0 warnings outside EDG; self-test 5182 lowering + 1571 rejection cases, 0 problems; VIR_CASES_MIN=5182 (scripts/check.sh, my one edit);
   format.sh --check (154) and --check-headers (12861) green. S/frozen/new3.
2. S/base3-wt, S/frozen/base3, S/base3/{st,vpr,rejections.txt,rej-out}. base3's 15248 .vpr are byte-identical to M4.7's base-e29ce979 (0 differ,
   0 one-sided; S/base3/m47-cross.txt). No corpus lint of base3.
3. V-1 by v_list.py over base3: S/v3-list.txt 127 (= the 113 + 14 of M4.7: both modes of function_type.c (doc example), fnptr_prog_command_table,
   fnptr_tab_struct_elem_search, and negative/ fnptr_prog_command_table_overrun, _untested, fnptr_tab_struct_elem_search_bound, _untested);
   S/v3-selftest.txt 37 (= v2's).
4. T-U new3 against base3 (unland.py --list): Viper and maps 30497: 30243 identical, 127 proved, 0 refused, 0 listed; self-test without s12_* 10288:
   10214 identical, 37 proved, 0 refused, 0 listed (S/base3/tu-{vpr,st}.log).  19 vlibc fixtures regenerated from W (compiled-in path), as before.
5. S/rerun3.txt (S/edg-backend/rerun3.py): 14 runs, exactly the 14 M4.7 programs above ("no text run before"). The other 113 V-1 programs, 37 V-1
   self-test cases, 38 s12_* cases and 100 texts of S12's 50 test files: .vpr and .map byte-identical to new2's.
6. Rejections: record new3 identical to base3 (5738 runs, 8157 lines); raw outputs 0 differ of 5738 (S/edg-backend/cmp_dirs3.py).
   The first base3 record was bad and was redone: freeze.sh had left W's EDG paths in base3-wt/build/env.sh, so cerastes-fe.sh refused the
   front-end tests (the record was not written; its raw outputs are S/base3/rej-out.bad). env.sh now names base3-wt's EDG. The regenerations
   made before the fix are unaffected (M4.7 cross-check above).
Not run: step 7 (the corpus, self-test and new tests' lint with the final lint): on the orchestrator's word, when lint-owner-report-8.md is there.
Old computer: health.log / full-check.log not copied, ~/cerastes-lanes/s12 left there (unreachable; clean-up at the close).
