// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_alias.c
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): two roots that are one block, both non-null: the callee needs the block's token twice and the loop holds it once. Unchanged by 19b: the conjunct between the two roots is the old one where the other root is not null
// Pre-registered from .claude/plans/s11-loop-places.md section 4 (Part B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
void both(struct acc *p, struct acc *q)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_block(q))
    CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_block(q));

void f(struct acc *a, int n)
    CERASTES_REQUIRES(cerastes_owns_block(a) && 0 <= n && n <= 100)
{
  struct acc *x = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    both(x, a);  // <- here
    i++;
  }
  free(x);
}
