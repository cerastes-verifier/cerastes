#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int k = 0;
    CERASTES_INVARIANT(0 <= k && k <= 2)
    CERASTES_DECREASES(2 - k)
    while (k < 2) {
      v[i].x = k;
      k = k + 1;
    }
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
