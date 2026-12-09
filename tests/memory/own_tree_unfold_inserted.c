// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 5 and 9: the instance written over a bare parameter (`t == NULL || cerastes_owns_block(t)` with a comparison beside it) and the `unfold` cerastes inserts before a statement that dereferences the pointer variable `t` (a read of `t->value`, a read of the link `t->left` into a local); the return folds `t` one node deep over the held instances of its two links
// Pre-registered from record 0073 items 5, 8 and 9, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_value_of(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  return t->value;
}

int tree_has_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  return l != NULL;
}

int tree_value_or(struct tree *t, int fallback)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) {
    return fallback;
  }
  return t->value;
}
