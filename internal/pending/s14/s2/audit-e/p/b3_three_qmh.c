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

void f(struct node *h, struct node *m, struct node *q)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && h->next == m && m != NULL && q != NULL)
    CERASTES_ENSURES(q != NULL && cerastes_owns_block(q) && m != NULL && cerastes_owns_block(m) && h != NULL && cerastes_owns_block(h))
{
  if (m->next != q) {
    abort();
  }
  CERASTES_FOLD(cerastes_owns_block(m));
  CERASTES_FOLD(cerastes_owns_block(h));
}
