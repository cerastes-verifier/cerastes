// expect: error check @ L38
// expect: error check @ L56
// mode: c23, c++20
// twin: tests/memory/loop_keep_bool_pointer.c
// Pins: record 0085 item 3: the bool cell and the pointer cell that the claims name are written by the loop itself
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
    s.f[2] = false;
    i = i + 1;
  }
  int r = 1;
  if (s.f[2] && !s.f[1]) {
    r = 7;
  }
  CERASTES_CHECK(r == 7);  // <- here
  return r;
}

int g(void)
{
  struct M t = {{5, 9, 6}};
  int y = 1;
  struct Q s = {{&t.m[0], &t.m[1], &t.m[2]}, &y};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(s.a[1] == &t.m[0] || s.a[1] == &t.m[1])
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.a[1] = &t.m[0];
    i = i + 1;
  }
  int r = *s.a[1];
  CERASTES_CHECK(r == 9);  // <- here
  return r;
}

int main(void)
{
  int r = f() * 0;
  r = r + g() * 0;
  return r;
}
