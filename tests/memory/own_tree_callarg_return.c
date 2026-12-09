// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11 (the argument `t->left` of a call that is a returned value): the reader's local takes `t->left`, the borrowing callee hands the subtree back, the `return` folds `t` on demand
// Pre-registered from record 0073 item 11 (the orchestrator's addition 1), before any run; verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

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

bool tree_left_has_ret(struct tree *t, int v)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  return tree_contains(t->left, v);
}
