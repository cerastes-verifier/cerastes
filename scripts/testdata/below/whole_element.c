#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  struct P t = {7, 8};
  int i = 1;
  int j = 2;
  CERASTES_INVARIANT(1 <= i && i <= 2 && j == 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[i].x = 5;
    v[i] = t;
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
