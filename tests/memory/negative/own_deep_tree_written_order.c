// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_tree_fold_written_deep.c
// Pins: 0073 item 17 and answer 1204: a WRITTEN fold closes exactly the node it names: `CERASTES_FOLD(cerastes_owns_block(l))` while `ll` is open is `permission` at that fold, whatever the depth of the function's on-demand folds
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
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
    return 1;
  }
  int v = ll->value;
  CERASTES_FOLD(cerastes_owns_block(l));  // <- here
  CERASTES_FOLD(cerastes_owns_block(ll));
  return v;
}
