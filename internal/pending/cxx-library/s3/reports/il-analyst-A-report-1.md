# il-analyst A, session 3: the wide comparison of the library's values

**Outcome: no row on which the front end gives a size, alignment, type or enumerator otherwise than a compiler.**
The only differing rows are EDG bug 0043's 34 wide-string rows over libc++ (the same 34 texts as session 1's
libcxx.differ.tsv; A = il-analyst-A/known-0043.txt). The compilers agree with each other on every row, -O0 and -O2.

Full set (A/rows-full.txt), asserted per library: libstdc++ 16 20086, 15 20050, libc++ 18074.
| library | compilers differ | front end differs |
| libstdc++ 16 (g++-16, clang) | 0 | 0 |
| libstdc++ 15 (g++-15, clang) | 0 | 0 |
| libc++ 21 (clang only) | 0 (O0 vs O2) | 34 (bug 0043) |
Extra headers (A/rows-ext.txt: experimental, ext, tr1): 742/742/32 rows, 0 and 0.
Negative control: 6 values changed by one, 6 reported. No row only one compiler compiles (g++ rejects none of clang's).

Front end: frozen/base cerastes-fe, the words of `cerastes --cerastes_print_edg_command c++20 --stdlib=X` less
-D__CERASTES__ (vlibc's directories kept), plus --no_code_gen --error_limit=100000, EDG_BASE from build/env.sh.

Fail-closed rejections seen (compilers accept; no wrong value):
- `#include <experimental/simd>`: internal error, templates.c:11207 (rc 3).
- `#include <experimental/filesystem>` (libstdc++): errors 852/1273/70 in stl_vector.h, new_allocator.h
  (path::_Cmpt incomplete); stock cpfe printed no error.
- std::experimental::net::is_executor<double>: error 131 in executor line 630 (a SFINAE case made a hard error).

Layout (step 5): nothing to generate. Refused under sizeof (C++): base (also empty or library), bit-field,
[[no_unique_address]], empty struct, union, alignas/aligned, packed, pragma pack, virtual, flexible and zero array,
reference and member-pointer members, private member, member function, ctor, default initializer, local struct,
class template, library class or enum member, nullptr_t, float, long double. C: bit-field, empty, anonymous,
_Alignas, packed, union, flexible, zero array, struct tm member. Accepted: plain structs of integer types (to
__int128, wchar_t, char8/16/32), double, pointers, function pointers, a program's enum, nested structs, arrays;
in C also sizeof(struct tm), sizeof(div_t).

For test-mutator (A/rows.txt, 14793 lines; 13528/13484/12022 rows):
- sections: includes, decls, session 1's 948, names by header, attribute/bit-field classes, templates over
  RowP1/4/8/16 (trimmed by A/trim.py from rows-full.txt: the compared set is the superset).
- kinds: `value noexcept(E)`; `same A , B`; conditions libstdc++, libc++, libstdc++>=16, libstdc++<16, comma lists.
- A/compare.py is a working prototype. Run 500-1000 rows per front-end file: the all-headers prefix costs 40-50 s,
  and many specializations in one file grow superlinearly (10k rows: 2-3 min; 21k rows: not done in 14 min).
- --no_code_gen exits 2 with "the cerastes back end did not run": not a failure. `verify` stops at 100 errors.
- trimmed rows.txt itself was not re-run, and its front-end time is not measured.
Not run: -std other than c++20; any check.sh stage; counsel (0 calls). AST dumps and trial files deleted (scripts remake them).
