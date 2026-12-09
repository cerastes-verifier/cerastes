// expect: error leak @ L65
// mode: c23, c++20
// twin: tests/memory/own_tree_bst.c
// Pins: 0073 item 12 (leaks, the node's own block): `tree_dispose` hands both subtrees back and never frees `t`: the open node's block (its token, liveness and cells) is held at the function's end and no instance covers it: one `leak` at the closing brace
// Pre-registered from record 0073 item 12 and port.md (T), before any run; one error (UNSURE: that the node's block reports as one `leak` at the function's closing brace, as own_tree_rec_dispose_forgets_right.c's subtree does)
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

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
  }
}  // <- here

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
