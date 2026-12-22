// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/heap_char_loop_cell_member.c
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): twin of heap_char_loop_cell_member.c: `s->k` is 5 across the loop, so `s->k == 4` is false: `check`, one error
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct rec { char c; int k; };

int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct rec *s = (struct rec *)malloc(sizeof(struct rec));
  if (s == NULL) {
    return -1;
  }
  s->c = 1;
  s->k = 5;
  char *r = &s->c;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  CERASTES_CHECK(s->k == 4);  // <- here
  free(s);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  free(p);
  return 0;
}
