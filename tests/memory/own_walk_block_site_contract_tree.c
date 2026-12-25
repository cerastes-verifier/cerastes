// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): a tree node: a walk down the left links, whose give-back returns the closed tree, in a function whose contract hands the root over by its block site
// Pre-registered from record 0071 item 6 (S14 session 2), before this file's first run on a build with the rule; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_zero_root(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(t != NULL && cerastes_owns_block(t))
{
  struct tree *n = t;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->left;
  }
}
