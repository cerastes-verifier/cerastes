// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_interior.c
// Pins: 0065 item 19 (S11 Part A keeps it): twin of heap_array_loop_cell_interior.c: the loop leaves `p[1]` 9, so `*r == 8` is false: `check`, one error
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 1;
  p[1] = 1;
  int *r = &p[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *r == 9)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  CERASTES_CHECK(*r == 8);  // <- here
  free(p);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
