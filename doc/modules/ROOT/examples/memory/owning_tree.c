// expect: verified
// expect: native-ok
// mode: c23, c++20
// A set that holds a tree through its `root` member: under `cerastes_owns_block(s)` the set owns the tree, and `set_add` and `set_dispose` hand it to `tree_insert` and `tree_dispose` through `s->root`.
// Derived from tests/memory/own_tree_holder_store_insert.c, own_tree_holder_dispose_root.c and own_tree_holder_local.c (their verified functions, composed).
// tag::source[]
#include <cerastes.h>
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

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

// tag::set[]
struct set {
  CERASTES_OWNING struct tree *root;
};

struct set *set_new(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->root == NULL)
{
  struct set *s = (struct set *)malloc(sizeof(struct set));
  if (s == NULL) {
    abort();
  }
  s->root = NULL;
  return s;
}

void set_add(struct set *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->root = tree_insert(s->root, v);
}

void set_dispose(struct set *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  tree_dispose(s->root);
  free(s);
}

int main(void)
{
  struct set *s = set_new();
  set_add(s, 5);
  set_add(s, 3);
  set_dispose(s);
  return 0;
}
// end::set[]
// end::source[]
