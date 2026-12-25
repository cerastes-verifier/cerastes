#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  bool flag;
};

void nodes_skip(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (c->flag) {
    if (c->next == NULL) {
      break;
    }
    c = c->next;
  }
}
