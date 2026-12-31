// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3, rule A on bool and pointer cells: a store to s.g leaves the elements of s.f, a store to s.b those of s.a
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct B {
  bool f[3];
  bool g;
};

struct Q {
  int *a[3];
  int *b;
};

struct M {
  int m[3];
};

int f(void)
{
  struct B s = {{true, false, true}, false};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.g = true;
    i = i + 1;
  }
  int r = 1;
  if (s.f[2] && !s.f[1]) {
    r = 7;
  }
  CERASTES_CHECK(r == 7);
  return r;
}

int g(void)
{
  struct M t = {{5, 9, 6}};
  int y = 1;
  struct Q s = {{&t.m[0], &t.m[1], &t.m[2]}, &y};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.b = NULL;
    i = i + 1;
  }
  int r = *s.a[1];
  CERASTES_CHECK(r == 9);
  return r;
}

int main(void)
{
  int r = f() * 0;
  r = r + g() * 0;
  return r;
}
