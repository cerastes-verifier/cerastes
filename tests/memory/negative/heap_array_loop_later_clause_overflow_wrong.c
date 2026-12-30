// expect: error overflow @ L22
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_later_clause.c
// Pins: the read of `*r` through the block's token in the copy of the earlier invariants that a later clause's overflow check is made under (the RANGE arm of the read chain): without it that copy reads 0, `*r == 1` is false in it, and the overflow is not reported
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the third invariant clause
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(50 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 1;
  int *r = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 1)
  CERASTES_INVARIANT(n + 2147483600 > 0)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  free(r);
  return 0;
}
