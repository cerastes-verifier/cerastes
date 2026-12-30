# edg-backend S, report 1 (size refusal ends)
**Outcome: built and proved; nothing of S's blocks.** A third test, reject_const_struct_copy_computed_member_wrong.cpp, lost its only refusal
(libstdc++ error postcondition, libc++ verified, as the compilers' sizeof says); the owner approved it (2161) and T replaced it with two tied tests.

## Diff (S/s.diff, src/backend/encode.cpp only; frozen S/frozen/s1)
- reject_library_size stays, narrowed: `__datasizeof` of a library class, and `sizeof`/`alignof` of a class that is not the library's own and holds one
  (new static class_of_the_size strips typerefs, references, arrays). The library's own class: nothing. Message text and position excuse unchanged.
- library_class_in: of_cxx_library (namespace std, or a file under the chosen row's directories) instead of in_std_namespace.
- bound_form: the expression operand's branch for library classes is gone; C4's reader judges it. Type operand unchanged.
- (c) field: source_corresp.decl_position (il_def.h 3341). --il_display: moves to the definition; a later `struct tm;` or `namespace __gnu_cxx
  { template<class, class> class __normal_iterator; }` does not move it, nor `template class` / `extern template`; incomplete class: first declaration.
  Instances (`__normal_iterator<...>`, `__alloc_traits<...>::rebind<T>`, own Oo<int>::Inn and a partial specialization) have the template's position.

## Ran
- build (no warning), --selftest 2284 passed (unchanged), format.sh --check OK.
- Viper, both drivers (regen_vpr.py): no file differs; only new: 6 new tests + library_size.cpp (base refuses them).
- scan.py all: 13888 runs, 3 differ: the test above, and the two deleted flips (removed by T during the run; measured before with this build:
  offset_wrong libstdc++ postcondition / libc++ verified; sizeof_wrong libstdc++ 2x subscript out of range L17, L36 / libc++ verified).
- Probes (S/edg-backend/sizes/table.txt; values.cpp with g++-16, clang++-21): every verdict after agrees with the compilers' sizes:
  s1,s2,s5,s7,s11,s17-s19,s21-s23, str/gnu_iter bounds, memb_cat_h verify under libstdc++ (32, 24, ...); libc++ (24, ...) errs where r is wrong.
  Still refused: cast/T(e)/T{e} (C7), expression operands also in case, constexpr, ensures, static_assert, global bound (C7/C4), std::array<int,3> (0024),
  sizeof(std::string[2]) (0063), __datasizeof, a program struct holding std::string (M7 and this rule), sizeof(Holder&) too.
- Refuses more than before, both under libstdc++ only: `sizeof(*(std::vector<int>::iterator*)0)` (C7) and `__datasizeof` of that iterator (verified before).

## Not done / for the orchestrator
- A holder class of a system header outside the library: by reading only (no -isystem; `#pragma system_header` is refused).
- Text that now is stale, not mine: doc/modules/ROOT/pages/verifying.adoc ~2264 ("The size of a class of the C++ library").
- Record 0084 ~154 ("One excuse by position is left") still true of the narrowed function. No counsel call. No stray files (one `--help/` of mine removed).
