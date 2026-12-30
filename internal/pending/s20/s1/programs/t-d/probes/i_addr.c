#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  int *p = &i;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 1 && (n == 0 ? i == 1 : i == 0))
  CERASTES_DECREASES(1 - n)
  while (n < 1) {
    v[i].x = 5;
    *p = 0;
    n = n + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
