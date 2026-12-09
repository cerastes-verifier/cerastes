// expect: rejected cerastes-unsupported_expression @ L29
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 11 and 'Not built' (home M8): an argument beyond `v->m`, here `t->left->left` (a member of a loaded link), of a call whose contract holds an instance: `unsupported_expression` at the argument, naming M8
// Pre-registered from record 0073 item 11 and 'Not built', before any run; one rejection (UNSURE: the tag, from `instance_call_stands_alone`'s argument refusal today)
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

void tree_drop_grandchild(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  tree_dispose(t->left->left);  // <- here
  tree_dispose(t->right);
  free(t);
}
