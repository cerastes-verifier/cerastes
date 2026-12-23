// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_invariant_read.c
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): twin of heap_array_loop_cell_invariant_read.c: the last value written is `n - 1`, so `*r == n` is false: `check`, one error
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };

int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) {
    return -1;
  }
  s->a = 1;
  s->b = 1;
  int *r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *r == i - 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = i;
    i++;
  }
  CERASTES_CHECK(*r == n);  // <- here
  free(s);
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
