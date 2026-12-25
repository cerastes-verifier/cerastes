// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/own_walk_block_site_contract_result.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the exchange gives the cells of the node the result points to and no fact about their values: the walk wrote them, so the `ensures` may not claim another value
// Pre-registered from record 0071 item 6 (S14 session 2), before this file's first run on a build with the rule; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *head_zero(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && r->value == 1)
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
  return h;
}
