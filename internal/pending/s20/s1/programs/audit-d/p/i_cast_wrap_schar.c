// casts
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 300 && -128 <= i && i <= 127)
  CERASTES_DECREASES(300 - n)
  while (n < 300) { if (0 <= i && i < 3) { v[i].x = 5; } i = (signed char)(i + 1); n = n + 1; }
  CERASTES_CHECK(v[1].x == 5);
  return 0;
}
