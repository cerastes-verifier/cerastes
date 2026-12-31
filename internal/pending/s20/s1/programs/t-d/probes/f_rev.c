#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 3) {
    v[i].x = 5;
    i = 1 + i;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
