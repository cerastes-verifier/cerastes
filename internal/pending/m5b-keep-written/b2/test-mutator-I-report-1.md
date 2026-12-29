# test-mutator-I report 1 (M5b keep-written, half B, session b2)

Result: 8 files (7 changed or new, plus redecl_contract_later_judged) 16 passed, 0 failed on the build with the fix; --check-headers ok (15803); mutate.py --validate exit 0. No commit, no expect: line of an existing test changed, no golden.

Tied to libc++ (code lines unmoved):
- tests/scalar/negative/reject_empty_braces_behind_a_less_than_in_arguments.cpp
- tests/scalar/negative/reject_empty_braces_in_a_later_contract.cpp
- tests/scalar/sizeof_operand_types.cpp
- tests/scalar/negative/sizeof_operand_types_cpp_wrong.cpp
The three reasons written in the Pins lines were confirmed with --stdlib=libstdc++.

New, tied to libstdc++ (mode: c++20; platform: linux):
- tests/annotations/negative/redecl_contract_later_libstdcxx.cpp (7 rows)
- tests/scalar/library_traits_libstdcxx.cpp (verified, native-ok with g++ and clang)
- tests/scalar/negative/library_traits_libstdcxx_wrong.cpp (8 postcondition rows)

Findings:
1. The rows must name the trait of `int` in the first declaration, as r13 does. With `(int)sizeof(int)` there, the build before the fix already refused all 7 (the zero-picked overload), so the file did not test the fix. Now rows 1 to 6 pass the old build (S/edg-backend-Y/before) and are refused by the new one; row 7 (remove_const_t) was refused before too.
2. The premise holds for clang++ only: g++ 15 reads hh(int{}, 1) as hh(char*, int), 4, as the front end does; clang++ reads 1.
3. tests/annotations/negative/redecl_contract_later_judged.cpp says in its Pins "r == 1 for gcc and clang": by (2) that is true of clang only. Not edited.

Counsel: none.
