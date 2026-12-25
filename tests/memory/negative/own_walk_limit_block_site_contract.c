// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/own_walk_block_site_contract_unfold.c
// Pins: 0077 item 8 (listed limit): a kept walk in a function whose contract hands the head over by its block site: the give-back returns the folded list and the `ensures` wants the open node, so the function ends `permission` (the same without a walk after a call that takes the list and gives it back)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_zero_from(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
}  // <- here
