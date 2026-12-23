// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): a root that is null at the loop's entry and assigned in the loop to the borrowed block: its places are off (the entry value is null), the block's own places carry the accesses through it
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    o = q;
    o->bal = i;
    i++;
  }
  free(q);
  return 0;
}
