#include <cerastes.h>

struct P {
  int x;
  int y;
};
struct M {
  int m[2][2];
};
struct R {
  struct P a[2];
};

void f(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  struct M s = {{{1, 1}, {1, 1}}};
  struct M t = {{{2, 2}, {2, 2}}};
  struct R q = {{{1, 1}, {1, 1}}};
  struct R r = {{{2, 2}, {2, 2}}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    s = t;
    q = r;
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
}
