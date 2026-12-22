// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_nested_member.c
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): the structure is freed BEFORE the loop (one line added, the check and the free after the loop dropped): the cell place is on with no amount, so the store in the loop has no permission: `permission`, one error
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };
struct outer { struct pair in; int z; };

int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct outer *s = (struct outer *)malloc(sizeof(struct outer));
  if (s == NULL) {
    return -1;
  }
  s->in.a = 1;
  s->in.b = 1;
  s->z = 3;
  int *r = &s->in.b;
  free(s);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;  // <- here
    i++;
  }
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
