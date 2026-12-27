// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: the element atom `cerastes_owns(p[1])` over `const int *p`: the callee writes through a cast and the caller passes its own array
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void set1(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))
    CERASTES_ENSURES(cerastes_owns(p[1]) && p[1] == 7)
{
  (void)n;
  ((int *)p)[1] = 7;
}

int f(void)
{
  int a[3] = {1, 2, 3};
  set1(a, 3);
  return a[1];
}
