// expect: error termination @ L21
// mode: c23, c++20
// A recursive call on the tree the function was given, not on a subtree: the tree does not get smaller.
// Derived from tests/memory/negative/own_tree_rec_dispose_self.c.
// tag::source[]
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_spin(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    t->value = 0;
    tree_spin(t);
  }
}
// end::source[]
