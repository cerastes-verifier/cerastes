// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_tree_unfold_written.c
// Pins: 0073 item 9 (home M8): a written `CERASTES_FOLD(cerastes_owns_block(t->left))` names a node through a load, not a pointer variable: `unsupported_annotation` at the `fold`
// Pre-registered from record 0073 item 9 and own_list_reject_fold_through_load.c, before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void fold_load(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  CERASTES_FOLD(cerastes_owns_block(t->left));  // <- here
}
