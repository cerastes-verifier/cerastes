// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/loop_keep_call_arguments.c
// Pins: record 0085 item 5: an argument that is a pointer variable stays unknown, so the member it points into is lost
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[3];
  int b[3];
};

void z(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{
  a[0] = 9;
}

int f(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int *q = s.b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z(q);
    i = i + 1;
  }
  CERASTES_CHECK(s.b[0] == 4);  // <- here
  return s.a[0] * 0 + s.b[1] * 0;
}

int main(void)
{
  return f();
}
