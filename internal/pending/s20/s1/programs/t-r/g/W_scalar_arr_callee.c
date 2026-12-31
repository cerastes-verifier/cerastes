#include <cerastes.h>
#include <stddef.h>
int gi[3];
void w(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{
  a[1] = 9;
}
void f(void)
    CERASTES_REQUIRES(cerastes_owns(gi) && gi[1] == 5)
    CERASTES_ENSURES(cerastes_owns(gi))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    w(gi);
    i = i + 1;
  }
  CERASTES_CHECK(gi[1] == 5);
}
