# edg-backend report 8 (M4.5f3 session 1): Audit A's SF1 and SF2, and the proof on frozen/a2

Outcome: both fixes built; every probe of the auditor's SF1 and SF2 is refused in both modes; the proof on `build/m4.5f3/s1/frozen/a2/` passes with no change to any base file. Outputs in `build/m4.5f3/s1/a2/`.
Freeze `frozen/a2`: cerastes ecf20840, cerastes-fe a454170d, cerastes-vir-selftest 9327a5db (the same file as frozen/a's: the self-test does not link the back end), `cerastes-fe.sh` copied from frozen/a; `git diff -- src include | sha256sum` = d2235e8f at the end of the run [R].

## The fixes
SF1 (`src/backend/annotation_checks.cpp`, new function before `is_spec_routine_cached`, called from it):
```
bool is_sequence_header_routine(a_routine_ptr r)   // name in {cerastes_seq_new_, _op_, _at_, _len_} AND declared in real_cerastes_header()
...
bool result {marked(r, Annot::predicate) || marked(r, Annot::pure) ||
             (is_spec_name(r->source_corresp.name) && is_spec_routine(r)) || is_sequence_header_routine(r)};
```
The test of the header is `physical_path((root_routine(r) or r)->source_corresp.decl_position) == real_cerastes_header()`, the same as `is_header_call_of`. Only these four; `cerastes_forall` and `cerastes_old_value_` are untouched (p/d1_preexisting_r4a.c still verifies, as the base's behaviour [R]).
SF2 (`src/backend/encode.cpp`, `seq_shape`, before reading the tag): refuse unless `f_get_type_qualifiers(param type, TRUE) == 0` and `f_get_type_qualifiers(pointee, TRUE) == 0` (typedefs read through; the outer sequence type's own const stays allowed).

## Probes [R] (`build/cerastes verify <p/file> --std=<mode> --cerastes_verify_selftest=silicon_timeout`, no Silicon; `p` = build/m4.5f3/s1/audit-a/p)
- `t5_hdr_typeof_code.c` (L6), `t5_hdr_typedef_code.c` (L3), `t5_hdr_array_bound.c` (L5): `spec_call_in_code` in c23 and c++20 (two errors each: `cerastes_seq_len_`/`_at_` and `cerastes_seq_new_`, the same line).
- `c4_noexcept_xx.c` (L3) and `t5_hdr_enum.c` (L3), c++20: `spec_call_in_code` (two errors each).
- `t5_hdr_typeof_seq_code.c` (L5): was `sequence` in the audit, now `spec_call_in_code` (`cerastes_seq_new_`), both modes: still refused (a different tag, one line).
- SF2: `e1_lookalike_const.c` (L4) and `r4c_qual_lookalike.c` (L7 to L10, four parameters): refused in both modes, as `pure_function` "a parameter has a type a contract cannot hold" (the generic refusal of any function pointer) instead of verifying; `e1_lookalike_const_mix.c`: EDG's own #167, as before.
- Unchanged: `d1_preexisting_r4a.c` accepted in both modes (forall/old_value_, out of scope, recorded by you).

## The proof on frozen/a2 [R]
1. `regen_vpr.py -j 6`: expected 10118, written 10118, missing 0 (the test-mutator's corrected tests now produce Viper). `vprdiff.py base/vpr a2/vpr`: 10118 entries, 9974 in both, **9974 identical, 0 differences**, 144 new-only (`a2/vprdiff.txt`). Against `a/vpr`: 10104 in both, 10104 identical, 0 differences, 14 new-only.
2. VIR self-test: "4361 lowering cases written, 1075 rejection cases checked, 0 problems"; `diff -rq base/selftest a2/selftest`: 0 changed, 0 only in base, 58 only-new files (the 29 `seq_a3_*` cases of report 7); identical to `a/selftest`.
3. `rejections.py --base base/rejections.txt --bin-dir frozen/a2 -j 6`: 3479 runs, 5466 lines; against base: **0 lines removed or changed**, 128 added, all in new `tests/annotations/negative/seq_*` files. Against `a/rejections.txt`: only added lines, all of new test files (the test-mutator's `seq_lookalike_const.c` -> `pure_function` L11; `seq_typeof_header_{array_bound,in_code,typedef}.c` -> `spec_call_in_code`; `seq_reject_address_of_at*.c`, `seq_reject_old_of_at*.c`); no line of a file in `a/rejections.txt` changed.
   `rejtexts.py a2/rej-out frozen/a2 -j 6`: 3479 runs; the 3399 base files: **exactly the 17 known differences** (15 Commit R rewordings + the 2 `reject_pure_returns_pointer.c` "or a sequence" texts of report 7; list in `a2/rej-out.diff`); all 3463 files of `a/rej-out`: 0 differ.
4. `run_tests.py --check-headers`: "8765 of 8765 headers ok, 0 orphan golden files, 1 skipped" (rc 0).
5. `scripts/format.sh --check`: "118 files conform".
No process of mine is left running. Not run: the test suite itself. SF3 (missing C twins for measure, element index, `_of` conversion, guard rows, predicate loops) is not mine.
