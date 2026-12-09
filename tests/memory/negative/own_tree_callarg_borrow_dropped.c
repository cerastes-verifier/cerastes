// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_borrow.c
// Pins: 0073 items 8 and 11 (a call that drops the subtree): `tree_dispose(t->left)` instead of the borrowing call: the left subtree's unit went to the callee for good, and the return's fold on demand over `t` needs it back: one `permission` at the return (the held row of the left link)
// Pre-registered from record 0073 items 8 and 11, before any run; one error (UNSURE: the line is the `return`, and the category the held row's `permission`)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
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

bool tree_left_has(struct tree *t, int v)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  tree_dispose(t->left);
  bool b = v == t->value;
  return b;  // <- here
}
