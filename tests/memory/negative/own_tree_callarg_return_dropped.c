// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_return.c
// Pins: 0073 items 8 and 11: the returned call consumes the subtree (`tree_has_consume` disposes it and hands nothing back): the return's fold on demand over `t` needs the left instance and finds it gone: one `permission` at the return
// Pre-registered from record 0073 items 8 and 11, before any run; one error (UNSURE: the line is the `return`, the category the held row's)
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

bool tree_has_consume(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  (void)v;
  tree_dispose(t);
  return false;
}

bool tree_left_has_ret(struct tree *t, int v)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  return tree_has_consume(t->left, v);  // <- here
}
