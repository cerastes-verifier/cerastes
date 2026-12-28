#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int in_walk(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  int v = 0;
  struct node *c = o;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->value = 1;
    if (have) {
      n->next = NULL;
    }
    v = have && n->next != NULL && n->next->value > 0;
    free(n);
    v = c->value;
    c = c->next;
  }
  return v;
}
