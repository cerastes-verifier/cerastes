#include <cerastes.h>
#include <stddef.h>
int gi[3];
void f()
    CERASTES_REQUIRES(cerastes_owns(gi) && gi[1] == 5)
    CERASTES_ENSURES(cerastes_owns(gi))
{
  int *q = gi;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    q[i] = 9;
    i = i + 1;
  }
  CERASTES_CHECK(gi[1] == 5);
}
