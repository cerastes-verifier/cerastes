// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/own_tree_fold_deep_missing.c
// Pins: 0073 item 17 over a tree: the third node `ll` is freed and `l->left` dangles: the return's nested fold of `ll` (below `l` below `t`) cannot take its block
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_deep_drop(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  if (l == NULL) {
    return 0;
  }
  struct tree *ll = l->left;
  if (ll == NULL) {
    return 1;
  }
  int v = ll->value;
  if (ll->left == NULL && ll->right == NULL) {
    free(ll);
  }
  return v;  // <- here
}
