// expect: error leak @ L35
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_nested.c
// Pins: a heap block allocated before two nested loops is not freed on the `return` from the inner one: the one `leak` row at the closing brace reports it, not `permission` at the `return`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, leak, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && -1 <= r && r <= 20)
{
  (void)q;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && 0 <= i && i < n)
    CERASTES_DECREASES(n - j)
    while (j < n) {
      if (i + j == 7) {
        return i + j;
      }
      j++;
    }
    i++;
  }
  free(p);
  return 0;
}  // <- here
