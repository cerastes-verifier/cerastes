// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 8 and 9 (more than one node open): a reader three nodes deep, `t`, `l = t->left` and `ll = l->left`: `l->left` opens `l`, `ll->value` opens `ll`; the written folds close `ll` and then `l`, and the return's fold on demand closes `t` one node deep over `l`'s instance (a `ll == NULL` path folds `l` before its return)
// Pre-registered from record 0073 items 8 and 9, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_deep(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  if (l == NULL) {
    return 0;
  }
  struct tree *ll = l->left;
  if (ll == NULL) {
    CERASTES_FOLD(cerastes_owns_block(l));
    return 1;
  }
  int v = ll->value;
  CERASTES_FOLD(cerastes_owns_block(ll));
  CERASTES_FOLD(cerastes_owns_block(l));
  return v;
}
