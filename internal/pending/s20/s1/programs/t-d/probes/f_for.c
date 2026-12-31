#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (i = 1; i < 3; i++) {
    v[i].x = 5;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
