// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 over a tree: a reader three nodes deep with the written fold of `ll` only: the return's fold on demand closes `l` and `t`
// Verifies since 0073 item 17 (S13); it pinned the one-node limit before (answer 1203)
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
  return v;
}
