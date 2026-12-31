#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 2 && 1 <= i && i <= 3)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    if (i < 3) { v[i].x = 5; }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 1 && 1 <= i && i <= 3)
    CERASTES_DECREASES(1 - j)
    while (j < 1) {
      int k = 0;
      CERASTES_INVARIANT(0 <= k && k <= 1 && 1 <= i && i <= 3)
      CERASTES_DECREASES(1 - k)
      while (k < 1) {
        if (i < 3) { i = i + 1; }
        k = k + 1;
      }
      j = j + 1;
    }
    n = n + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
