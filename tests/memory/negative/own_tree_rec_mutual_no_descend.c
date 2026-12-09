// expect: error termination @ L33
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_mutual_dispose.c
// Pins: 0073 item 10 (a cycle of two functions, one call that does not descend): `tree_dispose_odd` hands `t` itself to `tree_dispose_even`, which descends again: Silicon checks each call into the cycle, so the one non-descending call is one `termination` at that call; the call from `even` to `odd(t->left)` descends
// Pre-registered from record 0073 item 10, before any run; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose_odd(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t));

void tree_dispose_even(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose_odd(t->left);
    tree_dispose_odd(t->right);
    free(t);
  }
}

void tree_dispose_odd(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose_even(t);  // <- here
  }
}
