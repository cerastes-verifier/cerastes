// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18, the preprocessor channel (over-refusal check; Audit G5 note 6, probes audit-g5/r01_gnu_comma_paste.c and .cpp): the GNU extension `, ## __VA_ARGS__` forms no identifier and is no invalid-paste error; gcc and clang accept it: the program verifies. The twin is negative/pp_gnu_comma_paste_precondition.c (the same macro, an argument that breaks the callee's `requires`)
// Pre-registered from Audit G5 (auditor-report-8.md, note 6), before any run: verifies in both modes (the probes verified on g5)
#include <cerastes.h>

static int add2(int a, int b)
    CERASTES_REQUIRES(a >= 0 && a <= 100 && b >= 0 && b <= 100)
    CERASTES_ENSURES(r, r == a + b)
{
  return a + b;
}

#define ADD(a, ...) add2(a, ## __VA_ARGS__)

int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  return ADD(1, 2);
}
