// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4 and 6: a node with two children, both made by `tree_leaf`: the site over the result holds two instances over `r->left` and `r->right` of one predicate, the pair row `a == null || a != b` between two non-null distinct nodes passes (two different blocks), and the sibling row is not needed at a site (only a folded node has one)
// Pre-registered from record 0073 items 4, 6 and 8, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->right = NULL;
  t->value = value;
  return t;
}

struct tree *tree_with_both(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left != NULL && r->right != NULL)
{
  struct tree *a = tree_leaf(value);
  struct tree *b = tree_leaf(value);
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = a;
  t->right = b;
  t->value = value;
  return t;
}
