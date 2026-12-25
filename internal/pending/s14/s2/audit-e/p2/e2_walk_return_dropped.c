#include <cerastes.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_drop(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) {
    struct node *next = h->next;
    free(h);
    h = next;
  }
}

struct node *nodes_make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return NULL;
}

void f(struct node *h, struct node *o)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && o != NULL && cerastes_owns_block(o))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && o != NULL && cerastes_owns_block(o))
{
  nodes_drop(o);
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value == 1) {
      return;
    }
    n = n->next;
  }
  abort();
}
