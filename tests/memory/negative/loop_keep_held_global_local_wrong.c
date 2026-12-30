// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/loop_keep_held_global_local.c
// Pins: record 0085 item 3 A: the loop stores the local's member too, so what was known about it is lost
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct S {
  int n;
  int m;
};

struct P ga[3];

int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(cerastes_owns(ga))
{
  struct S s = {0, 7};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[i].x = i;
    s.m = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.m == 7);  // <- here
  return s.n * 0;
}

int main(void)
{
  return f();
}
