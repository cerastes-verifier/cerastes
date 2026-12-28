# test-mutator-H, report 5 (asm8), 17:21 New York

- c7 on asm8: whole set 90 passed, 0 failed (53 files); then the vector row went back into the accepted file and that file and its twin were measured again: pass.
- `mutate.py --validate` over the merged tree (all sets): clean.  (In my tree doc/ was a symlink, which made 44 doc equivalence entries read as stale; with a
  copy of doc/ there are none.)
- Changed in c7: scalar/empty_braces_of_a_plain_type.cpp (`of_an_enumeration` now `Mode{} == OFF ? 0 : 1`, claim 0: `Mode{} + 0` is refused, 0018 item 6),
  empty_braces_of_a_structure_alias.cpp, empty_braces_that_hide_no_type.cpp, NEW scalar/headers/empty_braces_at_the_end_of_a_head.h,
  negative/reject_empty_braces_behind_a_less_than_in_arguments.cpp (rej L28..34; the two label rows verified on asm6, both compilers give 1 and 2).  Twins unchanged.
- NEW headers in other sets: 2029 scalar/headers/{literal_before_macro_name_splice,literal_raw_over_lines}.h; back scalar/headers/
  {constant_prefixed_raw_length,literal_lengths_raw}.h; commit3 scalar/headers/overload_reach_arguments.h.  Their tests changed; all measured on asm8: pass.
- asm8 takes `cerastes::seq<std::vector<std::vector<int>>::size_type>{}`.
- COMMITS.md: 141 rows (headers included), lines checked, 0 differ.
