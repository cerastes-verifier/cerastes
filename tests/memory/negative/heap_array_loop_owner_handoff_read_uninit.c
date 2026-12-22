// expect: error uninitialized @ L23
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_owner_handoff_read.c
// Pins: 0065 item 19a and 0054 item 3 (e): the same loop beside the same `int` array, the block without a value at entry (the write `*w = 0` is gone): the flag clause is only given for a flag that was set at entry, so the read in the first iteration is `uninitialized`, one error
// Pre-registered from record 0065 item 19 "Amended by S11" and .claude/plans/s11-loop-places.md, before any run
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int *w = (int *)malloc(sizeof(int));
  if (w == NULL) {
    return 1;
  }
  CERASTES_OWNING int *v = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (i < 3 || v != NULL))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (i == 2 && v == NULL) {
      v = w;
    }
    if (*w != 0) {  // <- here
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
