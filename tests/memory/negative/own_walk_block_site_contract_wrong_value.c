// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/own_walk_block_site_contract.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the exchange gives the node's cells and no fact about their values: the walk wrote the head's value
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_zero_from(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && h->value == 1)
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
}
