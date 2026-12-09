// probe: the block site of a root and the nullable instance over the same root
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_site_and_instance(struct tree *t, struct tree *c)
    CERASTES_REQUIRES(cerastes_owns_block(t) && (t == NULL || cerastes_owns_block(t)) && cerastes_owns_block(c))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  (void)t;
  (void)c;
}
