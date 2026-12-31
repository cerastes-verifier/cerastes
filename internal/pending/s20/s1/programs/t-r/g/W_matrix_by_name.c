#include <cerastes.h>
#include <stddef.h>
int gm[2][3];
void f()
    CERASTES_REQUIRES(cerastes_owns(gm) && gm[1][1] == 5)
    CERASTES_ENSURES(cerastes_owns(gm))
{

  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    gm[1][i] = 9;
    i = i + 1;
  }
  CERASTES_CHECK(gm[1][1] == 5);
}
