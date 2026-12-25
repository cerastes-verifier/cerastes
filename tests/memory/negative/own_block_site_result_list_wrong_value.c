// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/own_block_site_result_list.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the exchange gives the node's cells and no fact about their values: the call may have written the result's value
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_touch([[maybe_unused]] struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
}

struct node *nodes_through(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && r->value == 1)
{
  nodes_touch(h);
  return h;
}
