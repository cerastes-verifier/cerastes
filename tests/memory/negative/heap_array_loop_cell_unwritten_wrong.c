// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_unwritten.c
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): twin of heap_array_loop_cell_unwritten.c: the cell is 4 and the loop does not write it, so `*r == 5` is false: `check`, one error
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
  s->a = 7;
  s->b = 4;
  int *r = &s->b;
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 4)
  CERASTES_INVARIANT(i == 0 || v == 4)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    v = *r;
    i++;
  }
  CERASTES_CHECK(*r == 5 && v == 4 && s->a == 7);  // <- here
  free(s);
  return v - 4;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
