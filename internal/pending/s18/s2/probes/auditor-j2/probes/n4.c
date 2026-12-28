#include "pre.h"
struct bnode {
  CERASTES_OWNING struct bnode *next;
  struct P in;
  int value;
};
int inside(struct bnode *o, struct bnode *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o)); o->value = 3; CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    n->next->in.x = 0;
    struct P *q = &n->next->in;
    CERASTES_CHECK(have != 0 && n->next->value <= 2147483647 && cerastes_forall(x_zero, q, 1));
  }
  return 1;
}
