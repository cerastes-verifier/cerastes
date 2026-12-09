// expect: error permission @ L79
// mode: c23, c++20
// twin: tests/memory/own_tree_bst.c
// Pins: 0073 items 5 and 8 (the sibling row, in the consumer (T)'s shape): a function added to (T) returns a node whose two links are the one subtree `a`: each store passes the value rule by the held instance and the return's fold on demand fails the sibling row `n->left == null || n->left != n->right`: one `permission` at the `return` ("... while `t->left` and `t->right` point to the same node"); the page example trees_shared_error.c is derived from this file
// Pre-registered from record 0073 items 5 and 8 and own_tree_result_shared_child.c, before any run; one error (UNSURE: the line is the return, as there)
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
    free(t);
  }
}

struct tree *tree_twins(struct tree *a, int v)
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
  return n;  // <- here
}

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
