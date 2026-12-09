// expect: error leak @ L23
// mode: c23, c++20
// The disposer hands the left subtree to `tree_dispose` and forgets the right one: it is still owned when the function ends.
// Derived from tests/memory/negative/own_tree_rec_dispose_forgets_right.c.
// tag::source[]
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    free(t);
  }
}
// end::source[]
