// expect: error leak @ L24
// mode: c23, c++20
// twin: tests/memory/own_tree_loop_descend_dispose.c
// Pins: 0073 items 10 and 12 (a loop over a tree that does not dispose the other side): without `tree_dispose(t->right)` the right subtree's instance is held at the back edge and the invariant does not carry it: one `leak` at the body's closing brace; the measure still descends (no `termination`)
// Pre-registered from record 0073 items 10 and 12, before any run; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_descend(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    struct tree *l = t->left;
    free(t);
    t = l;
  }  // <- here
}
