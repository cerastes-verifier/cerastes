// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/own_block_site_list_after_call.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the head's node is freed before the end: the exchange finds nothing to open and the site's rows report it
// Pre-registered from record 0071 item 6 (S14 session 2), before this file's first run on a build with the rule; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void head_set(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  nodes_dispose(h->next);
  h->next = NULL;
  free(h);
}
