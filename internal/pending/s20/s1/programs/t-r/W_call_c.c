#include <cerastes.h>
#include <stddef.h>
void wm(int a[][3])
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2))
{
  a[1][2] = 9;
}
void f(void)
{
  int c[2][2][3] = {};
  int i = 0;
  c[1][1][2] = 4;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    wm(c[i]);
    i = i + 1;
  }
  CERASTES_CHECK(c[1][1][2] == 4);
}
