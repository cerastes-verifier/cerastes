# test-mutator T3, report 1: items 1 to 4 done; all tests pass on frozen/js2; no existing expect: line changed; nothing committed.
## Tests (new; W)
- C9 (t-files-x.txt, +6): negative/template_list_opened_std (z_attr1, tied libstdc++), negative/template_list_value_of_types (`(T())` twice,
  `T() && U()`, `bool(T() & U())`, `(bool)T()`, cs_cast1), template_list_names + _wrong (parameter names, `...`, `const std::string&`, `void() const&`,
  function pointer, member pointer, a program's `struct data`), template_list_using_std_names + _wrong (`duration < 10 && n > 0`, `range`, `view`, `type`).
- Part S (t-files.txt, +5): library_class_size_layout (untied; unique_ptr 8, shared_ptr 16, tuple 8, optional 8, in_found_result<int*> 16,
  no-tail-padding and empty `[[no_unique_address]]` members) + negative/_wrong, _empty_wrong; negative/reject_library_class_layout_libstdcxx (9 row
  types, write-behind, three deep); negative/reject_library_decltype_operand (declval, construction, alias, alignof of a reference).
## The check
- rows: a new group at the end of scripts/stdlib_values.txt: the *_result templates nested in themselves, through single_view, tuple, optional.
  9 `differ libstdc++` rows (all sizeof), 8 equal ones. in_value_result and out_value_result are C++23: no rows.
- script: `differ TEST` now asks a `rejected` test whose refused line holds the row's text (spaces aside); `subject()`/NO_NAME removed (dead).
  Self-test: the name case replaced by refused-line cases; TEST -> reject_library_datasizeof.cpp; 36 OK.
- full run -j 8 before the script edit: 0 red, 52 known/differing, 188 s real at load 15-29 (113 s idle before; the new group alone costs 41 CPU-s,
  about 5 s at 8 jobs). The 130 s limit was not measured idle. After the edit: parse and the *_result rows pass.
## Final run, js2
- t-files + t-files-x (49 test files that exist; the 3 approved deletions gone): default 77 passed, 0 failed; libc++ 22 passed, 0 failed, 31 skipped.
- mutants: template_list_names + using_std_names (js2) 84 killed, 21 stillborn, 0 survivors; library_class_size_layout (s2; part S unchanged) 45 killed, 16 stillborn, 0.
- --check-headers ok (16604).
## For the orchestrator
1. S/orch/0083-7-addition.md (a) names `std::ranges::iterator_t<std::string>` as accepted ("one in the library's own text is the library's"); it is
   REFUSED, by 0084 C7 ("the operand of `__typeof__` or `decltype`"), on base too: fail closed, older. Drop the example (or say C7 refuses it).
2. Refused although g++ and clang agree (the price of (f), no test pins it): `sizeof(std::ranges::single_view<std::ranges::in_found_result<int*>>)` (16 both).
3. `int (&)[3]` as an argument is in C9's grammar but no accepted program can use it here (array rules refuse it first); untested.
Counsel calls: 0. Probes in S/test-mutator-T3/.
