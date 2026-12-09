// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 10 for a loop over a tree and item 11's argument form inside a loop (S59 (r)'s `tree_descend`): the loop descends the left side and disposes each right subtree as it goes; its measure is IMPLIED (one instance in the invariants, no `decreases`: the tree `t` owns gets smaller as `t = l`); `tree_dispose(t->right)` reads `t->right` into a local the loop's body declares (the holder rule admits it), the call hands that subtree over; the back edge folds `t = l` on demand
// Pre-registered from record 0073 items 10 and 11 and S59 (r), before any run; verifies in both modes (UNSURE: the call inside a predicate loop, record 0073 item 16's call trigger)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

void tree_descend(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    tree_dispose(t->right);
    struct tree *l = t->left;
    free(t);
    t = l;
  }
}
