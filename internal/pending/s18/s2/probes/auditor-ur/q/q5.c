#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int in_walk(struct node *o, struct node *n, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  int v = 0;
  struct node *c = o;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    v = have && c->next != NULL && c->next->next != NULL && c->next->next->value > 0;
    c = c->next;
  }
  free(n);
  return v;
}
