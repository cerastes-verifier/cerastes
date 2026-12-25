// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 10: the condition frees the payload of the node the walk stops at; the member is set to NULL behind the loop, so the node can be closed when the list is given back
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
  }
  c->data = NULL;
}
