// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 for a holder of a tree: the loop loads the one link leaf `f->root` of a block site over `struct forest` (one link leaf, pointing to a tree node): the liveness-only place of the root's block; the tree instance stays in the frame
// Pre-registered from record 0073 item 13, before any run; verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct forest {
  CERASTES_OWNING struct tree *root;
};

int forest_count_empty(struct forest *f, int k)
    CERASTES_REQUIRES(cerastes_owns_block(f) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(f) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (f->root == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
