// right
#include <cerastes.h>
struct B { int a; int b; int c; int d; int e; int f; int g; int h; };

int tail(void)
{
  struct B v[4] = {{0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}};
  struct B w[4] = {{0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}};
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 3)
  CERASTES_DECREASES(3 - n)
  while (n < 3)
  {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4) { v[i].a = i; v[i].b = i; v[i].c = i; v[i].d = i; v[i].e = i; v[i].f = i; v[i].g = i; v[i].h = i; i++; }
    int k = 0;
    CERASTES_INVARIANT(0 <= k && k <= 4)
    CERASTES_DECREASES(4 - k)
    while (k < 4) { w[k].a = v[k].a; w[k].b = v[k].b; w[k].c = v[k].c; w[k].d = v[k].d; k++; }
    n++;
  }
  return 0;
}
