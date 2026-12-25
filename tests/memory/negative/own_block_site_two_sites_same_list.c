// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_list.c
// Pins: 0071 item 6: two sites, `h` and the node `h->next` points to (list): the second exchange opens `q`, and the list behind `h` is no longer there
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void two_sites(struct node *h, struct node *q)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && h->next == q && q != NULL)
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && q != NULL && cerastes_owns_block(q))
{
  CERASTES_FOLD(cerastes_owns_block(h));
}
