// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/struct_owning_framed_loop_member.c
// Pins: F18 (iv-b): the member that the loop writes is not kept at its value from before the loop
// Pre-registered (M4.8 session 2), before this file's first run: check at `t.n == 0`
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int n;
  CERASTES_OWNING int *data;
};

int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct s s = {3, NULL};
  s.data = (int *)malloc(sizeof(int));
  struct s t = {0, NULL};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (i == 0 ? t.n == 0 : t.n == i - 1))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.n = i;
    i++;
  }
  CERASTES_CHECK(s.n == 3);
  CERASTES_CHECK(t.n == 0);  // <- here
  free(s.data);
  return s.n + t.n;
}
