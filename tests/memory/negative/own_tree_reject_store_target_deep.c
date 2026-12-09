// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_clear.c
// Pins: 0073 item 11 and 'Not built' (home M8): an assignment target beyond `v->m`, `t->left->left = tree_clear(l)`: `unsupported_expression` at the call (it is neither a statement of its own nor the right side of an assignment to a local)
// Pre-registered from record 0073 item 11 and 'Not built', before any run; one rejection (UNSURE: the diagnostic of the first refusal on this line; the dereference `t->left->left` is a listed limit and may be reported instead, with another tag)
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

void tree_reset_grandchild(struct tree *t, struct tree *l)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL && (l == NULL || cerastes_owns_block(l)))
{
  t->left->left = tree_clear(l);  // <- here
}
