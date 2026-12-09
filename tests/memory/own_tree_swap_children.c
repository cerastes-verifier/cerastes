// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4, 6 and 7: `tree_swap` loads both links of a site node into locals and stores them crosswise: each store's value rule holds by its second disjunct (the function holds the instance over the pointer it stores), and the return's two instances over `t->left` and `t->right` are the same two instances, held, pair row guarded
// Pre-registered from record 0073 items 6, 7 and 12, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_swap(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  struct tree *l = t->left;
  struct tree *rr = t->right;
  t->left = rr;
  t->right = l;
}
