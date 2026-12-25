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

struct node *f(struct node *a, struct node *b, int c)
    CERASTES_REQUIRES(a != NULL && cerastes_owns_block(a) && b != NULL && cerastes_owns_block(b))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  CERASTES_FOLD(cerastes_owns_block(a));
  CERASTES_FOLD(cerastes_owns_block(b));
  struct node *k = c != 0 ? a : b;
  struct node *o = c != 0 ? b : a;
  nodes_drop(a);
  (void)o;
  return k;
}
