// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: F18 (iv-b) (question 2209): a loop that leaves a structure local with an `owning` member alone and writes the `int` member of another structure local: the first keeps its `int` member and its block
// Pre-registered (M4.8 session 2) from the outcome of the probe internal/pending/s20/f18/f18_iv_b.c on this session's build, both modes, before this file's first run: verifies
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
  CERASTES_CHECK(t.n == 2);
  free(s.data);
  return s.n + t.n;
}
