// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11 ("Through a holder", the store `s->root = f(...)` with a call that takes no instance): `set_reset` disposes the old tree through the holder (the argument form) and stores `tree_new(v)` into `s->root` (the call assigned to a local the reader makes, then the store); the value rule passes (the new tree is a block the function holds, with its instance)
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

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

struct tree *tree_new(int v)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  n->value = v;
  return n;
}

void set_reset(struct set *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  tree_dispose(s->root);
  s->root = tree_new(v);
}
