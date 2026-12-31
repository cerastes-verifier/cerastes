// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/loop_keep_static_locals.c
// Pins: record 0085 item 3 A: the loop stores s.a[1] too, so what was known about it is lost
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[3];
  int n;
};

int f(void)
{
  static struct S s;
  static struct S t;
  s.a[1] = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.a[1] = i;
    s.a[1] = i;
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[1] == 5);  // <- here
  return s.a[0] * 0 + t.a[0] * 0;
}

int main(void)
{
  return f();
}
