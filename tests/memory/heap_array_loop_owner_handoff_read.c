// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19a (S11 Part A: the owners' flag clause reaches the cell place of a pointer local of an array-allocated type) and 0054 item 3 (e): owning_loop_handoff_read.c beside an unrelated function `g` that allocates `n * sizeof(int)`: the block `w` names is handed to the owner `v` in the loop, and `*w` is still initialized when read
// Pre-registered from record 0065 item 19 "Amended by S11" and .claude/plans/s11-loop-places.md, before any run
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int *w = (int *)malloc(sizeof(int));
  if (w == NULL) {
    return 1;
  }
  *w = 0;
  CERASTES_OWNING int *v = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (i < 3 || v != NULL))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (i == 2 && v == NULL) {
      v = w;
    }
    if (*w != 0) {
      abort();
    }
    i += 1;
  }
  free(v);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
