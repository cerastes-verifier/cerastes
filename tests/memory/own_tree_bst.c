// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2, 5, 7 to 12 over port.md (T), the binary search tree whole (the consumer of Part B): `struct tree` is a node with two links to its own type; `tree_insert` takes the instance over `t` and returns the instance over the result with `r != NULL` beside it (the fresh leaf is folded on demand at `return n;`, `t->left = tree_insert(t->left, v);` is item 11's rewriting with a local, the store passes the value rule by its second disjunct, at `return t;` the fold on demand finds both subtrees held); `tree_contains` hands a subtree out and gets it back (an instance over a parameter in both clauses, locals on purpose); `tree_dispose` is `tree_dispose(t->left); tree_dispose(t->right); free(t);` with the measure implied (the one instance of the `requires`); `main` inserts three values, searches and disposes
// Pre-registered from record 0073 items 1 to 12 and port.md (T) (S59 (r): the three functions verify), before any run; verifies in both modes (the whole of the program that own_tree_rec_bst_main.c, Part B's partial copy, checks in part)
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
