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
    CERASTES_REQUIRES(cerastes_owns_block(h) && h->next != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && h != NULL && cerastes_owns_block(h))
{
  struct node *m = h->next;
  struct node *k = m->next;
  if (k == NULL) {
    abort();
  }
  k->value = 1;
  if (k->next == NULL) {
    abort();
  }
  return k->next;
}
