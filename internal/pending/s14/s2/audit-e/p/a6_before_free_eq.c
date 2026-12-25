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

struct node *swap(struct node *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
    CERASTES_ENSURES(r, r == p)
{
  nodes_drop(p);
  return nodes_make();
}

void f(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  struct node *r = swap(h);
  (void)r;
}
