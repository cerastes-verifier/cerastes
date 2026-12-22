// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): both structures have a `char` array member: the array part of the later parameter's block, and its token, stay on beside the earlier parameter that may be null (what fails without 19b is the block's token at the call; the two parts are already apart there, member blocks being told apart by their parents); the contract stands in two clauses (one clause with the guarded `a` before `b`'s array part is text the lint refuses: internal/pending/s11/s1/lint-limits/)
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct rec { int k; char name[8]; };
void bump(struct rec *r)
    CERASTES_REQUIRES(cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(r));

void f(struct rec *a, struct rec *b, int n)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
    CERASTES_REQUIRES(cerastes_owns_block(b) && 0 <= n && n <= 8)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(b);
    if (a != NULL) {
      a->k = i;
    }
    b->name[i] = 'x';
    i++;
  }
  free(b);
  free(a);
}
