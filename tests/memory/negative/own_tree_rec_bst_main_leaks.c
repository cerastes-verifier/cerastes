// expect: error leak @ L44
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_bst_main.c
// Pins: 0073 items 5 and 12 (the caller owns what the result instance gave it): `main` inserts into the tree and never disposes it: the instance over `root` is held at the end of `main` (`main`'s return is checked like any other, question 123): one `leak` at the closing brace
// Pre-registered from record 0073 items 5 and 12, before any run; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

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

int main(void)
{
  struct tree *root = NULL;
  root = tree_insert(root, 5);
  root = tree_insert(root, 3);
  return 0;
}  // <- here
