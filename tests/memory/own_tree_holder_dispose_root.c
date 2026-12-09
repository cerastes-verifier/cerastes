// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11 "Through a holder" (the owner's, session 3): `tree_dispose(s->root)` with `s` a parameter whose block the function holds and `struct set { CERASTES_OWNING struct tree *root; }` a structure that is not a node: the argument `s->root` is read as a local the reader makes (initialized from `s->root` before the call), with no `unfold` first (the holder has no predicate: the block site holds the cell and the closure the instance over its value); `set_clear` stores NULL afterwards (the empty instance the site's `ensures` needs), `set_release` disposes and frees the holder
// Pre-registered from record 0073 items 4 and 11 ("Through a holder", argument form), before any run; verifies in both modes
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

void set_clear(struct set *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  tree_dispose(s->root);
  s->root = NULL;
}

void set_release(struct set *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  tree_dispose(s->root);
  free(s);
}
