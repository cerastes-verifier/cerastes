# lint-owner-c report 1 (S15 s3): the freeze of rows and structures, and the copy of a table entry

## Outcome
Ready. Both whole suites pass on the final files: test_lint_viper 3,347 (48 shards), test_lint_mutate 214 (24 shards), all rc 0, none skipped, files unchanged during the run [R lint-owner-c/suites.log, tlv/, tlm/].
0 reports [R lint-owner-c/logs]: base/vpr 17,909 and base/st 5,691 (only the known no-MANIFEST notice) on the final lint_viper.py; corpus const_arr_*/const_obj_*/const_table* (217 files, build of 16:59Z) and the VIR self-test (5,815) before and after the copy rule; orch/copylint (c23, c++20).
The copy (your message) is taken: nothing in selftest_cases107.inc needs re-pointing (rosa_copy_member_array is clean). **Owed: a test pair for `t = T[i];` in tests/ (test-mutator).**

## Files [R] (sha256 first 8)
lint_viper.py 46acfe56, lint_mutate.py aa005b9d, test_lint_viper.py 0c7ca75a, test_lint_mutate.py f148776e. NEW, untracked, to add: 28 files in scripts/testdata/part_a/ (fz_sarr_*, ro_copy_*, ro_arr_mixed).
If Audit A reads the lint: snapshot a1 (17:04Z) holds a partial state; read these files.

## What the new rules accept (positive; anything else is a report) [R code]
- `fz_sarr_E`: only the text generated from the leaves of the element of an array it is called on, read from that array's (or the structure's) allocation; a row's name must spell its cell and count. A call: an allocated local or a `fz__` temporary bound once, N equal to the allocation's.
- Exit of such an array: per value leaf one row over all elements (and cells) `perm(L.v_T) == write / 2`, category internal, behind the marked rows.
- Initializer stores into elements: constant indices, forwards (element, leaf, cell); the self-test's decayed form `loc(block_of(P), offset_of(P) + J)` is read as `loc(member(S, m), J)`.
- `ro_copy_flag_rows` (about 45 lines): the exact lines from `ga := loc(GB(), 0)` of a TAGGED block, `E := loc(block_of(ga), offset_of(ga) + i)`, `t := loc(member(E, m), 0)`, amount, two acc rows, the flags row, to `copy_arr_s(d, t, M, a)`, with `alloc_<type>` stating M flags at m. The mutable-global copy stays refused (contrast ro_copy_mutable).
  A false admission hides no fault: the row is an assert, and `copy_arr_<t>` requires the source's flags.

## Proof the rules bite [R]
- Mutants: 10 new freeze-sarr-*/freeze-cells-* classes, the fz_arr_ call/method classes now over fz_sarr_ too, `ro-arr-copy-flags`: all refused (TestFreezeClasses, TestFreezeSarrClasses, RoArrClassTests).
- Six weakenings in a shadow tree each fail a test (logs/weak-final.txt; lens-anywhere after its test was tightened).
- Hand texts orch/lastcell (renamed to the lowering's spellings): N-1 fails at "exactly the cells", missing leaf / hole / short column at the generated text (hand2.py).

## Also changed
- An older false report: a mutable global matrix's length row in front of a `const` matrix's group ("out of place"); found by const_arr_row_param.
- `lint_fn_cells` keeps from a pinned freeze and an accepted exit row (const tables of function pointers in rows and structures were refused).
- Mutate generator: a temporary's binding is not a "use" (one equivalent mutant).

## For you
1. GL3 S1: NOT taken, to M8: nothing in a __wf says which address a formal's ghost `hv_<n>` has.
2. notes/s9.md entry (yours): text in lint-owner-c/s9-entry.md (the predecessor's two limits and mine).
3. M4.5e3 merge: in lint_viper.py none of the keep-out functions is edited (the driver gained lines at view_lines and lint_fn_cells); new classes are in the freeze-* and ro-arr slices of lint_mutate.py.
Counsel calls: none. Context: well past 350k; replace me for any further lint work. No process of mine is running.
