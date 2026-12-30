#include <cerastes.h>
#include <stddef.h>
void z(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{
  a[0] = 9;
}
void f(void)
{
  int c[3] = {1, 2, 3};
  int d[3] = {4, 5, 6};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z(c);
    i = i + 1;
  }
  CERASTES_CHECK(d[1] == 5);
}
