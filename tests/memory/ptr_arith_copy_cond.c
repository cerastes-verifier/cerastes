// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2 (question 480; audit round B2, k01): a whole-structure copy whose structure has an array member and whose source is a conditional of two address forms, *(c ? p - 1 : &v[0]): accepted (the rejection of the source *(p - k) looks for the form itself, and this one has the conditional as the wrapper; the audit found it verifies and its Viper passes the lint), the copied element a[1] is 2 on both arms; the twin claims 5
// Pre-registered from the auditor's probe k01_cond.c (verified, both modes, build/m4.5e2/audit-B2/copy), before any run on the recomposed joined build: verifies
#include <cerastes.h>
#include <stddef.h>
struct Q { int a[2]; int k; };
struct O { struct Q in; int z; };
int f(int c)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q t = *(c ? p - 1 : &v[0]);
  return t.a[1];
}
