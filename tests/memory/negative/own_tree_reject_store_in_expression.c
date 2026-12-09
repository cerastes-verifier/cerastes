// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_clear.c
// Pins: 0073 item 11 and 'Not built' (home M8): `v->m = f(...)` inside a larger expression (the initializer of another local): the call is not a statement of its own: `unsupported_expression` at the call
// Pre-registered from record 0073 item 11 and 'Not built', before any run; one rejection (UNSURE: the position the diagnostic names: the call or the assignment; one line either way)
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

struct tree *tree_clear(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, r == NULL)
{
  tree_dispose(t);
  return NULL;
}

void tree_reset_twice(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  struct tree *p = (t->left = tree_clear(t->left));  // <- here
  (void)p;
  tree_dispose(t->right);
  free(t);
}
