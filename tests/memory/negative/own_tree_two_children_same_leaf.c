// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/own_tree_two_children.c
// Pins: 0073 item 6 (`a == b != NULL` at a return): the one leaf `c` stored into both links of the returned node: the site's two instances over `r->left` and `r->right` are the same non-null pointer, so the pair row `a == null || a != b` fails: one `permission` at the return ("promises ... on return, but they may be for the same object")
// Pre-registered from record 0073 item 6, before any run; UNSURE: whether Silicon's own exhale of the second unit is also reported (item 6 says it stands behind the row)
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
  struct tree *c = tree_leaf(value);
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = c;
  t->right = c;
  t->value = value;
  return t;  // <- here
}
