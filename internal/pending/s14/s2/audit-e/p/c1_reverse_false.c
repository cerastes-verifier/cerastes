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

struct node *f(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
    CERASTES_ENSURES(1 == 2)
{
  struct node *n = h->next;
  h->next = NULL;
  struct node *r = h;
  CERASTES_FOLD(cerastes_owns_block(r));
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && (r == NULL || cerastes_owns_block(r)) && r != NULL)
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *m = n->next;
    n->next = r;
    r = n;
    n = m;
  }
  return r;
}
