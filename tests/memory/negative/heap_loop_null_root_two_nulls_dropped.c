// expect: error leak @ L40
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_two_nulls.c
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): each iteration allocates a block and drops it, beside the null roots: the back-edge leak row's exemption is for the blocks the loop's places hold, so this one is `leak` at the loop body's closing brace
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

int f(struct acc *p, int n)
    CERASTES_REQUIRES((p == NULL || cerastes_owns_block(p)) && 0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(p);
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (o != NULL) {
      o->bal = i;
    }
    if (p != NULL) {
      p->bal = i;
    }
    struct acc *t = (struct acc *)calloc(1, sizeof(struct acc));
    if (t != NULL) {
      t->bal = i;
    }
    i++;
  }  // <- here
  free(q);
  free(p);
  return 0;
}
