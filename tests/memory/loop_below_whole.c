// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6: a whole element (v[i] = s) and a structure member of one (w[i].t = u) stored at the growing index keep every leaf of the elements below it
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct Q {
  struct P t;
  int n;
};

int whole(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  struct P s = {9, 9};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i] = s;
    i++;
  }
  CERASTES_CHECK(v[0].x == 0 && v[0].y == 2);
  return v[0].x;
}

int member(void)
{
  struct Q w[3] = {{{0, 2}, 1}, {{0, 4}, 1}, {{0, 6}, 1}};
  struct P u = {9, 9};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    w[i].t = u;
    i++;
  }
  CERASTES_CHECK(w[0].t.x == 0 && w[0].t.y == 2);
  return w[0].t.x;
}

int main(void)
{
  int r = whole() * 0;
  r = r + member() * 0;
  return r;
}
