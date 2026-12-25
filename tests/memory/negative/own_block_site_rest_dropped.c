// expect: error leak @ L20
// mode: c23, c++20
// twin: tests/memory/own_block_site_list_after_call.c
// Pins: 0071 item 6 (question 1421): `h->next` overwritten and the node folded: the rest of the list is dropped, and behind the exchange only the leak rows see it (list)
// Written from Audit E's program p/d2_rest_dropped.c (S14 session 2), which ran on the frozen build e1 before this file's first run; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void f(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  h->next = NULL;
  CERASTES_FOLD(cerastes_owns_block(h));
}
