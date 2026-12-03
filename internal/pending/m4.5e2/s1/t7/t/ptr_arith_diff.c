// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 4: p - q of two pointers into one object: the one-object row passes, the value is the difference of the offsets (element addresses held in locals, locals, a parameter; &a[3] - &a[1] written in one expression is not here: C's front end folds it to an integer constant, tests/memory/negative/ptr_arith_reject_pointee.c)
// Pre-registered from record 0065 item 4, before any run: verifies
#include <cerastes.h>

long span(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[4] = {1, 2, 3, 4};
  int *hi = &a[3];
  int *lo = &a[1];
  return hi - lo;
}

long locals(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[4] = {1, 2, 3, 4};
  int *e = a + 3;
  int *s = a;
  return e - s;
}

long param_span(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == n)
{
  (void)n;
  return (p + n) - p;
}
