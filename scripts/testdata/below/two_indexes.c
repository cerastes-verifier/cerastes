#include <cerastes.h>
struct P { int x; int y; };
void f(void)
{
  struct P v[3];
  struct P w[3];
  v[0].x = 7; w[0].x = 8;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int j = 1;
    CERASTES_INVARIANT(1 <= j && j <= 3)
    CERASTES_DECREASES(3 - j)
    while (j < 3) { w[j].x = 5; j = j + 1; }
    v[i].x = 5;
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 7);
  int k = 1;
  CERASTES_INVARIANT(1 <= k && k <= 3)
  CERASTES_DECREASES(3 - k)
  while (k < 3) { v[k].y = 5; k = k + 1; }
}
