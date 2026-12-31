// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3, rule A: a store to a named object leaves the other named objects and the other member paths of the same one: s.n and t.a[2] keep s.a and t.n, v[i].x keeps v[1].y
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[4];
  int n;
};

struct P {
  int x;
  int y;
};

int f(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  struct S t = {{0, 0, 0, 0}, 6};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    t.a[2] = 7;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3 && t.n == 6);
  return s.a[0] * 0 + s.n * 0 + t.a[0] * 0 + t.n * 0;
}

int g(void)
{
  struct P v[3] = {{1, 2}, {3, 4}, {5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = i;
    i = i + 1;
  }
  CERASTES_CHECK(v[1].y == 4);
  return v[0].x * 0 + v[1].y * 0;
}

int main(void)
{
  int r = f() * 0;
  r = r + g() * 0;
  return r;
}
