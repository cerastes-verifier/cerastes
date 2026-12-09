// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10 and S59 (r) (`tree_unheld2`): a recursive call on a parameter `q` whose tree the function does not hold, with `q != NULL && q != t` (so the fold on demand over `q` cannot be skipped and the call does not recurse on `t` itself, which would be a real `termination` error too): the fold on demand's row alone, one `permission` at the call
// Pre-registered from record 0073 item 10, before any run; one error (UNSURE: whether the contract's pointer comparison `q != t` of a pointer the function does not own brings a `pointer-comparison` or `lifetime` error beside the `permission`, as own_list_store_unheld.c's unheld parameter did)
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

void tree_unheld(struct tree *t, struct tree *q)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && q != NULL && q != t)
{
  tree_unheld(q, q);  // <- here
  tree_dispose(t);
}
