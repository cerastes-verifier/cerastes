// expect: error leak @ L26
// mode: c23, c++20
// twin: tests/memory/own_tree_swap_children.c
// Pins: 0073 items 7 and 12: the swap stores `rr` into `t->left` and NULL into `t->right`: the instance over the old left tree `l` is held and is neither null nor the value of a leaf: one `leak` at the closing brace
// Pre-registered from record 0073 items 7 and 12, before any run; one error First-run correction (question 160): the C++ run printed EDG's warning #550 (`l` set but never used) for `(void)l;`; the use is now a comparison with NULL that aborts.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_swap(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  struct tree *l = t->left;
  struct tree *rr = t->right;
  if (l == NULL) {
    abort();
  }
  t->left = rr;
  t->right = NULL;
}  // <- here
