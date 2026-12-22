// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): two roots that are one block (`x = a`) beside a root that may be null: the block has one token place (the two stay apart), the null root takes it from neither
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

void f(struct acc *o, struct acc *a, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && cerastes_owns_block(a) && 0 <= n && n <= 100)
{
  struct acc *x = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(x);
    a->bal = i;
    if (o != NULL) {
      o->bal = i;
    }
    i++;
  }
  free(x);
  free(o);
}
