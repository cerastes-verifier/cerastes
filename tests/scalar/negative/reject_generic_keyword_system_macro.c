// expect: rejected cerastes-unsupported_expression @ L10
// verify-options: --cerastes_verify_selftest=system_fixture
// c-only: `__generic` is a keyword of EDG's C mode
// twin: tests/scalar/generic_keyword_longer_name.c
// Pins: record 0084 C6, question 2016: the keyword that a system header's macro supplies at a position of a verified file is the file's
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>
#include <sysfix_generic.h>

int f(int n) CERASTES_ENSURES(r, r == n) { [[maybe_unused]] int a[1] = {n}; [[maybe_unused]] int b[1] = {n}; return SYSFIX_GENERIC(1.0,,, n, a[0], b[0],,,); }  // <- here
