#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    int i = 1 + n;
    v[i].x = 5;
    n = n + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
