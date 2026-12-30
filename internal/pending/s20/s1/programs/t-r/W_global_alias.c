#include <cerastes.h>
#include <stddef.h>
struct G { int a[4]; int n; };
struct G gs;
int main(void)
{
  int *q = &gs.a[2];
  gs.a[2] = 3;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    gs.n = i;
    *q = 7;
    i = i + 1;
  }
  CERASTES_CHECK(gs.a[2] == 3);
  return 0;
}
