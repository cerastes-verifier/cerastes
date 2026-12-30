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
  CERASTES_INVARIANT(1 <= i && i <= 3 && 0 <= n && n <= 1)
  CERASTES_DECREASES((3 - i) * 2 + 1 - n)
  while (i < 3) {
    if (n == 0) { n = 1; continue; }
    switch (i) {
      case 1: v[i].x = 5; i = i + 1; break;
      default: v[i].x = 6; i = i + 1; break;
    }
    n = 0;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
