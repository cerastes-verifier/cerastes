// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/loop_keep_named_objects.c
// Pins: record 0085 item 4: the spared place is written through an alias (a store through a bare pointer value reaches every place of its type)
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[4];
  int n;
};

int f(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  int *q = &s.a[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    *q = 7;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);  // <- here
  return s.a[0] * 0 + s.n * 0;
}

int main(void)
{
  return f();
}
