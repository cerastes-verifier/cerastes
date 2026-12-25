#include <cerastes.h>
#include <stdlib.h>

struct item {
  CERASTES_OWNING struct item *next;
};

struct box {
  CERASTES_OWNING struct box *next;
  CERASTES_OWNING struct item *items;
};

void box_walk(struct box *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
    CERASTES_ENSURES(b == NULL || cerastes_owns_block(b))
{
  CERASTES_INVARIANT(b == NULL || cerastes_owns_block(b))
  while (b != NULL) {
    struct item *p = b->items;
    CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
    while (p != NULL) {
      p = p->next;
    }
    b = b->next;
  }
}
