// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/own_block_site_result_from_call.c
// Pins: 0071 item 6: the list returned may be empty and the `ensures` asks for a node
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return NULL;
}

struct node *nodes_fresh(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  return nodes_make();
}
