// expect: error out-of-bounds @ L27
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_array_member.c
// Pins: 0065 item 19b (S11 Part B: the guard of a token place says `O != null ==> block_of(A) != block_of(O)` for another root O; `block_of(null)` is unconstrained): the precondition allows one more iteration than the array has elements (`n <= 9`, the array has 8): the store is one past the end at `i == 8`; the contract stands in two clauses (one clause with the guarded `a` before `b`'s array part is text the lint refuses: internal/pending/s11/s1/lint-limits/)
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
    CERASTES_REQUIRES(cerastes_owns_block(b) && 0 <= n && n <= 9)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(b);
    if (a != NULL) {
      a->k = i;
    }
    b->name[i] = 'x';  // <- here
    i++;
  }
  free(b);
  free(a);
}
