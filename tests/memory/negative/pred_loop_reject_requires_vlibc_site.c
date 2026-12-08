// expect: rejected cerastes-unsupported_statement @ L31
// mode: c23
// c-only: cerastes_owns_vlibc_block is a vlibc atom the C++ front end rejects (the pin is about the loop beside it)
// twin: tests/memory/pred_loop_beside_site.c
// Pins: 0071 item 11 ('Any other `requires` atom than block sites over pointer parameters is refused as before, in `predicate_loop_ok`, `settle_predicate_loops` and `check.cpp`'s `predicate_loop_rules`', home M8): a user's predicate loop beside `cerastes_owns_vlibc_block(p)` (an `OwnsBlock` atom of the vlibc kind is not item 11's site): `unsupported_statement` at the loop (C only: the front end rejects the atom in C++)
// Pre-registered from record 0071 item 11, before any run; one rejection: `unsupported_statement` at the `while`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int tally(int *p, int k)
    CERASTES_REQUIRES(cerastes_owns_vlibc_block(p) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_vlibc_block(p))
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
  CERASTES_UNFOLD(nodes(n));
  return 0;
}
