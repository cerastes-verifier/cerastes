// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11 ("Through a holder", the owner: "Build both"): `s->root = tree_insert(s->root, v)` through a holder that is not a node: the call is assigned to a local the reader makes (its argument `s->root` read through another local, no `unfold` first), then the store `s->root = <the local>` (a store into a holder's link leaf from a local, built since Part A); the block site's `ensures` takes the instance over the new value
// Pre-registered from record 0073 items 7 and 11 (the owner's store through a holder), before any run; verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct set {
  CERASTES_OWNING struct tree *root;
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

void set_add(struct set *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->root = tree_insert(s->root, v);
}
