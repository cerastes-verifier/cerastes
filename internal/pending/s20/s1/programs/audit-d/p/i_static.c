// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int j = 0;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3 && 0 <= j && j <= 3)
  CERASTES_DECREASES(3 - j)
  while (j < 3)
  {
    if (j == 1) { i = i + 1; } else { if (i < 3) { v[i].x = 5; } }
    j = j + 1;
    switch (j) { case 1: if (i < 3) i++; break; case 2: break; default: break; }
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
