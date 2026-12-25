#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

bool more(int k) CERASTES_ENSURES(true);

void nodes_walk(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  for (;;) {
    if (!more(0)) {
      break;
    }
    if (c == NULL) {
      break;
    }
    c = c->next;
    if (!more(k)) {
      break;
    }
    if (more(k + 1)) {
      return;
    }
  }
}
