// expect: error leak @ L23
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 items 10, 11 and 12 (a call that drops a subtree): `tree_dispose` without its second call: the right subtree's instance is held at the end of the function and nothing hands it back: one `leak` at the closing brace
// Pre-registered from record 0073 items 11 and 12, before any run; one error (the recursive call on the left still descends: no `termination`)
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
    free(t);
  }
}  // <- here
