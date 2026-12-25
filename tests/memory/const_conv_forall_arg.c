// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: a cast that drops `const` as the argument of a quantifier's function, in a postcondition
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe a14p), before this file was first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool small_at(int i, int *a, int n)
{
  return !(0 <= i && i < n) || a[i] <= 3;
}

void f(const int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3) && cerastes_forall(small_at, (int *)a, 3))
{
  int *m = (int *)a;
  m[0] = 1;
  m[1] = 2;
  m[2] = 3;
}
