// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 over a tree: the two children of the second node are swapped; the nested fold of `l` finds two different subtrees
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int swap_below_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  if (l == NULL) {
    return 0;
  }
  struct tree *x = l->left;
  l->left = l->right;
  l->right = x;
  return 1;
}
