#include <cerastes.h>

struct P {
  int x;
  int y;
};

void set7(int *q)
  CERASTES_REQUIRES(cerastes_owns(*q))
  CERASTES_ENSURES(cerastes_owns(*q))
{
  *q = 7;
}

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 2;
  CERASTES_INVARIANT(2 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    set7(&v[1].x);
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
