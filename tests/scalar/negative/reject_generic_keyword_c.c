// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// c-only: `__generic` is a keyword of EDG's C mode
// twin: tests/scalar/generic_keyword_longer_name.c
// Pins: record 0084 C6, question 2016: the keyword `__generic` (EDG's type-generic selection) is refused by its name after macro expansion: written, formed by a paste, in a contract
// No native check: gcc and clang reject the word
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

#define P(a, b) a##b

int directly(int n) CERASTES_ENSURES(r, r == n) { [[maybe_unused]] int a[1] = {n}; [[maybe_unused]] int b[1] = {n}; return __generic(1.0,,, n, a[0], b[0],,,); }  // <- here
int by_paste(int n) CERASTES_ENSURES(r, r == n) { [[maybe_unused]] int a[1] = {n}; [[maybe_unused]] int b[1] = {n}; return P(__gene, ric)(1.0,,, n, a[0], b[0],,,); }  // <- here
int in_a_check(int n) CERASTES_ENSURES(r, r == n) { [[maybe_unused]] int a[1] = {n}; [[maybe_unused]] int b[1] = {n}; CERASTES_CHECK(__generic(1.0,,, n, a[0], b[0],,,) <= 2147483647); return n; }  // <- here
