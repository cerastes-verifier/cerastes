// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/own_walk_block_site_contract_other_head.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the exchange gives the node's cells and no fact about their values: the walk started behind the head, so nothing says that the head's value is zero
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_zero_tail(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && h->value == 0)
{
  struct node *n = h->next;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
}
