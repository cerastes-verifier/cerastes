#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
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

struct node *replace(struct node *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  nodes_dispose(p);
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    return NULL;
  }
  m->next = NULL;
  m->value = 0;
  return m;
}
void f(struct node *h, int k)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value == k) { break; }
    n = n->next;
  }
  n = replace(n);
}
