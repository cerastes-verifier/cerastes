// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/loop_keep_named_objects.c
// Pins: record 0085 items 2 and 3, rule A: a copy of a member structure reaches the places below it (an extension of the path), and only those
#include <cerastes.h>
#include <stddef.h>

struct T {
  int a[2];
};

struct S {
  struct T in;
  int n;
};

int f(void)
{
  struct S s = {{{1, 2}}, 5};
  struct T u = {{9, 9}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    s.in = u;
    i = i + 1;
  }
  CERASTES_CHECK(s.in.a[1] == 2);  // <- here
  return s.in.a[0] * 0 + s.n * 0 + u.a[0] * 0;
}

int main(void)
{
  return f();
}
