// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: the offset range `cerastes_owns_range(p + 1, n)` over `const int *p`: the callee writes through a cast and the caller passes its own array
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void setr(const int *p, int n)
    CERASTES_REQUIRES(n > 0 && n < 100 && cerastes_owns_range(p + 1, n))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)n;
  ((int *)p)[1] = 7;
}

int f(void)
{
  int a[4] = {1, 2, 3, 4};
  setr(a, 3);
  return a[0];
}
