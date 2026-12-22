// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_loaded.c
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): the check after the loop says the first pointer is null; the precondition also allows a block
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
struct two { struct acc *x; struct acc *y; };

void f(struct two *h, int n)
    CERASTES_REQUIRES(cerastes_owns(*h) && (h->x == NULL || cerastes_owns_block(h->x)) && cerastes_owns_block(h->y) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*h))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(h->y);
    if (h->x != NULL) {
      h->x->bal = i;
    }
    i++;
  }
  CERASTES_CHECK(h->x == NULL);  // <- here
  free(h->y);
  free(h->x);
}
