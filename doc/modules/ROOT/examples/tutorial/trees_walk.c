// expect: verified
// expect: native-ok
// mode: c23, c++20
// A search down a binary search tree as a loop: it goes down one link in each iteration and leaves the tree as it is.
// Derived from tests/memory/own_walk_tree_search.c.
// tag::source[]
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

// tag::contains[]
bool tree_contains(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (v == t->value) {
      return true;
    }
    if (v < t->value) {
      t = t->left;
    } else {
      t = t->right;
    }
  }
  return false;
}
// end::contains[]

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

int main(void)
{
  struct tree *root = (struct tree *)malloc(sizeof(struct tree));
  if (root == NULL) {
    abort();
  }
  root->left = NULL;
  root->right = NULL;
  root->value = 5;
  bool found = tree_contains(root, 3);
  (void)found;
  tree_dispose(root);
  return 0;
}
// end::source[]
