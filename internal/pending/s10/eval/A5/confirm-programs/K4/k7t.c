#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int a;
  int b;
  int c;
};

struct H {
  int *p;
  int n;
};

struct S gs;

void pokeg(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(gs.b))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(gs.b))
{
  *p = 9;
  gs.b = 9;
}

int work(void)
    CERASTES_REQUIRES(cerastes_owns(gs.a) && cerastes_owns(gs.b) && cerastes_owns(gs.c))
{
  gs.b = 2;
  struct S t = {1, 2, 3};
  gs.c = 3;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && t.b == 2)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    pokeg(&gs.a);
    i = i + 1;
  }
  return 1 / (t.b == 2) - 1;
}

int main(void)
{
  return work();
}
