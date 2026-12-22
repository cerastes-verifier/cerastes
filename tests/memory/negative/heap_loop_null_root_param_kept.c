// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_param.c
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): the callee takes the block and does not give it back: an iteration ends without the token it began with, the back-edge row reports `permission` at the loop body's closing brace
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

void keep(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a));

void f(struct acc *a, struct acc *b, int n)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && cerastes_owns_block(b) && 0 <= n && n <= 100)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    keep(b);
    if (a != NULL) {
      a->bal = i;
    }
    i++;
  }  // <- here
  free(b);
  free(a);
}
