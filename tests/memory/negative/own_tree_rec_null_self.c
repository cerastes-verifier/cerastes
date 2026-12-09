// expect: error termination @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10 and probe q1a_null_self: `f(NULL)` when `t` is NULL: nothing was unfolded, the callee's null tree is not smaller than the caller's null tree: one `termination` at the call (both modes in the probe)
// Pre-registered from record 0073 item 10 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_null_self(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) {
    tree_null_self(NULL);  // <- here
  } else {
    tree_null_self(t->left);
    tree_null_self(t->right);
    free(t);
  }
}
