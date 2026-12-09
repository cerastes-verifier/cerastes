// expect: rejected cerastes-unsupported_expression @ L31
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 11 and 'Not built' (home M8): an argument that is a member of a call's result, `pick(t)->left`: `unsupported_expression` at the argument
// Pre-registered from record 0073 item 11 and 'Not built', before any run; one rejection (UNSURE: the declaration of `pick` with no contract brings no second diagnostic)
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

struct tree *pick(struct tree *t);

void tree_drop_picked(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  tree_dispose(pick(t)->left);  // <- here
  tree_dispose(t);
}
