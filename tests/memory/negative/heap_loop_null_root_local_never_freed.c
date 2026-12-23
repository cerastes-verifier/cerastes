// expect: error leak @ L40
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_local.c
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): the borrowed block is never freed (the `free(q)` after the loop dropped): the function returns still holding it
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

int f(struct acc *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return -1;
  }
  if (o != NULL) {
    o->n = 7;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(o == NULL || o->n == 7)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (o != NULL) {
      o->bal = i;
    }
    i++;
  }
  CERASTES_CHECK(o == NULL || o->n == 7);
  free(o);
  return 0;
}  // <- here
