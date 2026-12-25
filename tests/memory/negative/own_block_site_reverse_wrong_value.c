// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/own_block_site_reverse.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the exchange gives the node's cells and no fact about their values: the node's value is not known after the loop
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_reverse_nonempty(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && r->value == 1)
{
  struct node *done = NULL;
  struct node *p = h;
  CERASTES_INVARIANT(done == NULL || cerastes_owns_block(done))
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  CERASTES_INVARIANT(done != NULL || p != NULL)
  CERASTES_DECREASES(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    struct node *next = p->next;
    p->next = done;
    done = p;
    p = next;
  }
  return done;
}
