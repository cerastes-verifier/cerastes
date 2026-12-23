// expect: error leak @ L31
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_heap_local.c
// Pins: the `return` inside the loop does not free the block: `leak` at the closing brace (before S12 the false `permission` of the `return` hid it)
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, leak, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && -1 <= r && r <= 1)
{
  (void)q;
  int *p = (int *)malloc(sizeof(int));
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
      return 1;
    }
    i++;
  }
  free(p);
  return 0;
}  // <- here
