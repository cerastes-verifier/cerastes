// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/loop_keep_value_param.c
// Pins: record 0085 item 3 A: the loop stores the parameter's member p.m, so what was known about it is lost
#include <cerastes.h>
#include <stddef.h>

struct S {
  int n;
  int m;
};

int f(struct S p)
{
  struct S s = {0, 7};
  p.m = 3;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p.n = i;
    p.m = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.m == 7);
  CERASTES_CHECK(p.m == 3);  // <- here
  return s.n * 0 + p.n * 0;
}

int main(void)
{
  struct S a = {1, 2};
  return f(a);
}
