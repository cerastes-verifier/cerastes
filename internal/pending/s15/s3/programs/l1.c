#include <cerastes.h>
struct Q { int a; int b[2]; };
struct P { struct Q v[2]; int m[2][2]; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  const struct P s = {{{2, {3, 4}}, {n}}, {{5}, {6}}};
  const struct Q t[2] = {{n, {3, 4}}, {2}};
  const int mm[2][3] = {{n, 2, 3}};
  int j = 0;
  int x = 0;
  int *p = &x;
  CERASTES_INVARIANT(0 <= j && j <= 2 && p == &x)
  CERASTES_DECREASES(2 - j)
  while (j < 2) {
    *p = s.v[j].a + t[j].b[0] + mm[j][0] + s.m[j][0] - (s.v[j].a + t[j].b[0] + mm[j][0] + s.m[j][0]);
    j = j + 1;
  }
  return x;
}
