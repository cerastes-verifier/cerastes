// probe: the block site of one root twice in a requires
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_twice(struct tree *t, struct tree *c)
    CERASTES_REQUIRES(cerastes_owns_block(t) && cerastes_owns_block(t) && cerastes_owns_block(c))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  (void)t;
  (void)c;
}
