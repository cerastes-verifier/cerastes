// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4, 7 and 8: a node with one child: the new node `t` stores the leaf `c` (a block site the function holds) into `t->left`, NULL into `t->right`; at the return the fold on demand over the site's leaf `t->left` folds `c` one node deep (its two empty instances held), the link `t->right` is the empty instance
// Pre-registered from record 0073 items 4, 7 and 8, before any run; verifies in both modes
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

struct tree *tree_with_left(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left != NULL && r->right == NULL)
{
  struct tree *c = tree_leaf(value);
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = c;
  t->right = NULL;
  t->value = value;
  return t;
}

