// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/own_walk_cond_payload_reset.c
// Pins: 0077 items 7 and 10: the condition frees the payload of the node the walk stops at and the walk is left by its test: the node cannot be closed, so the give-back fails at the loop
// Registered from record 0077 and Audit C (S14), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING int *data;
  int value;
};

bool eat(int *q)
    CERASTES_REQUIRES(q == NULL || cerastes_owns_block(q))
    CERASTES_ENSURES(r, r)
{
  free(q);
  return true;
}

void nodes_eat_last(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES((h == NULL || cerastes_owns_block(h)))
{
  struct node *c = h;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (c->next != NULL || !eat(c->data)) {
    c = c->next;
  }  // <- here
}
