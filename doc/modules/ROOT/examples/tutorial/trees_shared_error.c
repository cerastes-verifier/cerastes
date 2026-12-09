// expect: error permission @ L27
// mode: c23, c++20
// A node whose two links point to the same subtree: one subtree cannot have two owners.
// Derived from tests/memory/negative/own_tree_result_shared_child.c.
// tag::source[]
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_two(struct tree *a, int v)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = a;
  n->right = a;
  n->value = v;
  return n;
}
// end::source[]
