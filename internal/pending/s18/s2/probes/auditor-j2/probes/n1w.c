#include "pre.h"
// a node that carries an array of structures; a check's quantifier through a pointer into the node behind the link
struct bnode {
  CERASTES_OWNING struct bnode *next;
  struct P pts[3];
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
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    n->next->value = 1;
    n->next->pts[0].x = 0;
    n->next->pts[1].x = 0;
    n->next->pts[2].x = 0;
    struct P *q = n->next->pts;
    CERASTES_CHECK(have != 0 && n->next->value == 1 && cerastes_forall(x_zero, q, 4));
  }
  return 1;
}
