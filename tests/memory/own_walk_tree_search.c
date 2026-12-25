// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 1 to 9: a tree descent with a `return true` inside the loop (item 5: the step before a jump)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

bool tree_contains(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (v == t->value) {
      return true;
    }
    if (v < t->value) {
      t = t->left;
    } else {
      t = t->right;
    }
  }
  return false;
}
