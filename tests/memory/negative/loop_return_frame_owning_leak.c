// expect: error leak @ L25
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_owning_local.c
// Pins: the owning local is not freed before the `return` inside the loop: its lifetime-end row reports `leak` at that `return`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, leak, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && -1 <= r && r <= 1)
{
  (void)q;
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *p = i;
    if (i == 3) {
      return 1;  // <- here
    }
    i++;
  }
  free(p);
  return 0;
}
