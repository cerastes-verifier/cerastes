// expect: rejected cerastes-config_macro_read @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A2's B2 (the shared reader hides a direct read): `DROP(0'$' '"')` makes the reader pair the quotes one off, so the live `__OPTIMIZE__` after it sat inside what the reader took for a string literal; gcc and clang -O2 take `SEEN` as 1, c5 verified it as 0. A direct read of a listed name (group B) at the `#if` line
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/e01_hidden_direct.c), before any run on c6 (it is not frozen yet): the direct read, at the `#if` line. The test-mutator confirms or corrects the line on c6 (question 160).
#include <cerastes.h>
#define DROP(x)
#if DROP(0'$' '"') __OPTIMIZE__ DROP('"' '9'9) + 0
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
