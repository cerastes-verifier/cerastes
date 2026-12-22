// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): a parameter's block borrowed by a callee in a loop beside an EARLIER parameter that may be null at the loop's entry (spike 4, r1): the token place of the later parameter is on
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

void f(struct acc *a, struct acc *b, int n)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && cerastes_owns_block(b) && 0 <= n && n <= 100)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(b);
    if (a != NULL) {
      a->bal = i;
    }
    i++;
  }
  free(b);
  free(a);
}
