# edg-backend-W report 1: job 1 (walker.cpp); job 2 waits for "go"

## Change (uncommitted in W; S/drafts/final/walker.diff)
- src/backend/walker.cpp, `collect`, case iek_routine: every attribute of `r->unattached_contract_attributes` goes into
  `g_secondary_copies`; the set's comment now says it holds both kinds of repeats. Nothing else changed.
- The list can hold only must-match registered attributes: its one writer, `keep_unattached_contract_attribute`
  (attribute.c 5180), is called only for `is_must_match_registered_attribute` (kind ak_registered + RAF_MUST_MATCH, 5292),
  and templates.c 7380 passes keep_dropped FALSE. In the cerastes table that is requires, ensures, decreases. So no filter:
  an unrecognized attribute cannot be on it.
- Both branches (orphans in the primary file, "outside the primary file") test the set at the same `continue`.

## Results
- Goldens: 136 test files (the 137th grep hit is tests/README.md), 326 runs, 0 failed, no golden edited.
- scripts/walker_oracle.py: 136 goldens, 1924 facts checked, 0 failed. build/cerastes --selftest: 1613 passed.
- scripts/format.sh --check: 183 files conform.
- Listing against the old pin (S/frozen/p3base/cerastes-fe), every .c/.cpp under tests/annotations and
  doc/modules/ROOT/examples (1750 files, each mode): 2786 runs, 13 differ, all only in the line wrapping of a diagnostic that
  quotes the cerastes.h path (S/p3/include against W/include); they are
  tests/annotations/negative/{macro_define_cerastes_h_value_after,macro_define_cerastes_old_value,
  macro_define_cerastes_unfolding,macro_redefine_requires_macro,seq_class_reject_null_constants}.cpp and
  seq_macro_define_{ghost,lemma,len,seq}.c (c23 and c++20). The 5 runs on vlibc headers need vlibc's include dirs before the
  system ones (edg-backend-W/vlibc.sh): identical.
- Header that repeats a contract (edg-backend-W/probe/: in the header, in the primary file after the header, template,
  member, decreases, unused repeat): new listing == old pin's, for the primary file and for the "outside the primary file"
  warnings. With the new pin and the unfixed walker (S/frozen/asm3) the same probes give extra `<unknown owner>` entries
  and 5 extra outside warnings, so the probe sees the change.
- An unrecognized attribute written after the parameter list of a later declaration (`[[foo::bar]]`) is listed neither by
  the old pin nor now (the existing g_fn_type_attrs rule); not touched.

## Commands
ninja -j 6 -C W/build/cmake (W/build/cerastes and cerastes-fe rebuilt with the fix, 14:16); run_tests.py -j 6 over
edg-backend-W/golden.txt; walker_oracle.py; build/cerastes --selftest (these through S/tools/memrun, MEM_ONE=16G);
format.sh --check; edg-backend-W/cmp.py (output cmp.log, cmp/, codes.txt).

No commit, no golden or expect: line, nothing under third_party, doc or internal, S/asm untouched. Counsel calls: 0.
