// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4, 7 and 8: `tree_adopt_left` takes the site of a node `t` whose `left` is NULL and the site of a node `c`, stores `c` into `t->left` (the store's value rule by its first disjunct: the function holds `c`'s token), and hands `t` back with a non-null left: four instances in one `requires` clause list (the guarded pair rows between all pairs at a caller)
// Pre-registered from record 0073 items 4, 6, 7 and 8, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_adopt_left(struct tree *t, struct tree *c)
    CERASTES_REQUIRES(cerastes_owns_block(t) && t->left == NULL && cerastes_owns_block(c))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->left != NULL)
{
  t->left = c;
}
