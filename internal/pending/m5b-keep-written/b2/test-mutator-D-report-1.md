# test-mutator-D report 1 (M5b keep-written b2): set C7, 2026-12-28

## Outcome
S/drafts/c7/ (19 files) on S/frozen/dev4: every refusal at the marked lines, every positive verifies (Silicon), every wrong twin fails at the marked
lines. No wrong program verifies on dev4 among these units. Audit T's findings are NOT in the set (not received).

## Files for the commit (all under S/drafts/c7/, W's relative paths)
| file | expected (build dev4) | native |
|---|---|---|
| tests/memory/negative/reject_operand_type_malloc.c | rej-unsup-expr L12 | - |
| tests/memory/negative/sizeof_operand_malloc_wrong.c | out-of-bounds L15 | - |
| tests/memory/negative/sizeof_operand_old_const_wrong.c | postcondition L11 | - |
| tests/memory/sizeof_operand_malloc.c | verified | native-ok |
| tests/memory/sizeof_operand_old_const.c | verified | native-ok |
| tests/scalar/negative/reject_decltype_extension.cpp | rej-unsup-expr L16,18,19,20 | - |
| tests/scalar/negative/reject_operand_type_forms.c | rej-unsup-expr L18,19,20,21,22,23,24,25,26 | - |
| tests/scalar/negative/reject_operand_type_library.cpp | rej-unsup-expr L19,20,21,22,23,24 | - |
| tests/scalar/negative/reject_operand_type_null_arm.c | rej-unsup-expr L13,14,15,16,17 | - |
| tests/scalar/negative/reject_operand_type_places.c | rej-unsup-expr L15,22,30,40,49 | - |
| tests/scalar/negative/reject_typeof_enumeration_operator.c | rej-unsup-expr L17,18,19,20,21,22,23 | - |
| tests/scalar/negative/reject_typeof_qualified_lvalue.c | rej-unsup-expr L11,12,13 | - |
| tests/scalar/negative/reject_typeof_u8_element.c | rej-unsup-expr L9,10 | - |
| tests/scalar/negative/sizeof_operand_types_cpp_wrong.cpp | postcondition L17,25,31,44,51 | - |
| tests/scalar/negative/sizeof_operand_types_c_wrong.c | postcondition L17,23,31,40,47,55 | - |
| tests/scalar/negative/sizeof_operand_types_wrong.c | postcondition L18,25,31,37,44,52,61 | - |
| tests/scalar/sizeof_operand_types.c | verified | native-ok |
| tests/scalar/sizeof_operand_types_c.c | verified | native-ok |
| tests/scalar/sizeof_operand_types.cpp | verified | native-ok |

native-ok files: gcc 16 and clang 21 (C) / g++ 16 and clang++ 21 (C++), -Wall -Wextra -Werror, exit 0. New claims also run as binaries:
- accepted forms: C prints 1 20 16 8, C++ 2 2 2 1 2 (libstdc++ and libc++): the claims.
- library file: libstdc++ (g++, clang++) returns 4 1 1 1 1 4; libc++ 4 2 2 2 2 4 (the claims).
- extension file: clang++ returns 5 5 5 5, g++ 16 5 1 5 1; the claims are all 1.

## What bites on S/frozen/base (Silicon)
Every unit of every refusal file verifies on base (each file gives `verified`), so each pins something.

## Changed since test-mutator-C's drafts (new tests; old copies in S/test-mutator-D/bak/c7-from-C/)
- reject_typeref_underlying_type.cpp merged into reject_operand_type_library.cpp (library call; std::memory_order by the builtin, the trait, an alias, a cast, sizeof).
  Its old `__underlying_type(small)` refusal (own enumeration) is now a must-verify in sizeof_operand_types.cpp.
- sizeof_operand_types.cpp/_cpp_wrong.cpp: underlying type of own enumerations (builtin, trait), decltype(&f), comparisons of a function pointer.
- sizeof_operand_types_c.c/_c_wrong.c: __typeof__(&f), sizeof of ==, !=, !, &&, ||, ?: over function pointers, a fixed-type enumerator inside an operator.
- sizeof_operand_types.c: a contract over `sizeof r` and `sizeof p`.
- reject_typeof_enumeration_operator.c: +`+c`, `~c`, `n ? c : c`.
- reject_operand_type_places.c: + a contract on a function that <unistd.h> declared first (`alarm`).
- reject_decltype_extension.cpp: + `return __extension__ s.m` in a `decltype(auto)` function; its header now says which binaries return 5.

## Checks
- run_tests.py --check-headers in a copy with the set: 15581 of 15581 ok, 0 orphan goldens.
- lint_viper over the Viper of the 10 positive and twin files (one mode each): clean.
- NOT run: run_tests.py on the set (my runner S/test-mutator-D/run.py instead; the harness in the copy refused on the EDG stamp), format, mutation.
- Counts, lists, floors of scripts/: none moves (the floors are VIR self-test counts). Doc examples: none added.

## No pin possible (an older gate refuses first; fail-closed)
- A qualified anonymous member under __typeof__ (decision 0043 item 2); deduced operators over an enumeration (0018 item 6).
- `sizeof(u8"ab")` in C, which C7 (i) lists as accepted, is refused by the array-type-in-sizeof gate (also on base).
- `std::underlying_type<E>::type` for any enumeration (0024 item 6).

## Not started
Sets 2 (2029, 2034, C5: pp5 is named), pin (2143), commit3 and back. Counsel 0 of 2. Nothing of mine is running.
