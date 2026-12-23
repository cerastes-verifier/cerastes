// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_member_param.c
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): vacuity twin of heap_array_loop_cell_member_param.c: after the loop `i == n`, so `CERASTES_CHECK(i < n)` is false: `check`, one error (the state after the loop is not contradictory)
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int a;
  int b;
};

void f(struct S *s, int n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= n && n <= 100)
{
  int *x = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *x = i;
    i += 1;
  }
  CERASTES_CHECK(i < n);  // <- here
  free(s);
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
