// expect: error leak @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_site_touch.c
// Pins: 0073 items 7 and 12 (the second link dropped, under a site; probe E5): the same store under the block site of `t`: one `leak` at the closing brace
// Pre-registered from record 0073 items 7 and 12 and the auditor's probe E5, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_drop_right_site(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  t->right = NULL;
}  // <- here
