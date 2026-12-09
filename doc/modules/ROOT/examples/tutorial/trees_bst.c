// expect: verified
// expect: native-ok
// mode: c23, c++20
// A binary search tree: each node owns its two subtrees, the recursive functions take and return the tree a pointer owns, and the measure of each recursion is the tree itself.
// Derived from tests/memory/own_tree_bst.c.
// tag::source[]
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

// tag::struct[]
struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};
// end::struct[]

// tag::insert[]
struct tree *tree_insert(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  if (t == NULL) {
    struct tree *n = (struct tree *)malloc(sizeof(struct tree));
    if (n == NULL) {
      abort();
    }
    n->left = NULL;
    n->right = NULL;
    n->value = v;
    return n;
  }
  if (v < t->value) {
    t->left = tree_insert(t->left, v);
  } else if (v > t->value) {
    t->right = tree_insert(t->right, v);
  }
  return t;
}
// end::insert[]

// tag::contains[]
bool tree_contains(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) {
    return false;
  }
  if (v == t->value) {
    return true;
  }
  if (v < t->value) {
    struct tree *l = t->left;
    bool in_left = tree_contains(l, v);
    return in_left;
  }
  struct tree *r = t->right;
  bool in_right = tree_contains(r, v);
  return in_right;
}
// end::contains[]

// tag::dispose[]
void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}
// end::dispose[]

// tag::main[]
int main(void)
{
  struct tree *root = NULL;
  root = tree_insert(root, 5);
  root = tree_insert(root, 3);
  root = tree_insert(root, 8);
  bool found = tree_contains(root, 3);
  (void)found;
  tree_dispose(root);
  return 0;
}
// end::main[]
// end::source[]
