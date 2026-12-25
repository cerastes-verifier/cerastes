// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 5 (cold read, finding 5; table T-P): a walk that reads `t->left->value` and goes right: the opened node below the passed one is closed before the step
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_right_spine_hits(struct tree *t, int x)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  int hits = 0;
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (t->left != NULL && t->left->value == x) {
      hits = 1;
    }
    t = t->right;
  }
  return hits;
}
