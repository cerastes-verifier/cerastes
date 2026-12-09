// expect: error uninitialized @ L25
// mode: c23, c++20
// twin: tests/memory/own_tree_result_nonnull.c
// Pins: 0073 items 5 and 8 (the result's fold on demand): `tree_new` never writes `value`: the fold on demand over the returned leaf has the block's flag row, the single `uninitialized` at the return
// Pre-registered from record 0073 items 5 and 8, before any run; one error (UNSURE: category as own_tree_leaf_value_unset.c)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_new(void)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  return n;  // <- here
}
