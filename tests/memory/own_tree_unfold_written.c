// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 8 and 9: the written forms over a pointer variable to a tree node: `CERASTES_UNFOLD(cerastes_owns_block(l))` before two reads of `l->value` and `CERASTES_FOLD(cerastes_owns_block(l))` after them, `l` the node `t->left` owns; the fold of `l` is written so that the return's fold on demand over `t` finds `t->left`'s instance held
// Pre-registered from record 0073 items 8 and 9, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_peek_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  if (l == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(l));
  int a = l->value;
  int b = l->value;
  if (a != b) {
    abort();
  }
  CERASTES_FOLD(cerastes_owns_block(l));
  return a;
}
