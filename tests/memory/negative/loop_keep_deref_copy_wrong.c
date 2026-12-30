// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/loop_keep_named_objects.c
// Pins: record 0085 items 2 and 4: a structure copy through a bare pointer value reaches every leaf of its type
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[4];
  int n;
};

int f(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  struct S t = {{9, 9, 9, 9}, 0};
  struct S *p = &s;
  struct S *q = &t;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *p = *q;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);  // <- here
  return s.a[0] * 0 + s.n * 0 + t.n * 0;
}

int main(void)
{
  return f();
}
