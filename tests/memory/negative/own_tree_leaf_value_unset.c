// expect: error uninitialized @ L25
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 8 (the block's rows): the leaf's `value` is never written: the fold on demand's flag row of the block is the single `uninitialized` at the return
// Pre-registered from record 0073 item 8 by the pattern of own_list_create_value_unset.c, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->right = NULL;
  (void)value;
  return t;  // <- here
}
