// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_dispose_root.c
// Pins: 0073 item 11 (through a holder: the holder is not a block site): `set_clear_unheld` requires only `s != NULL`, so the function owns neither `s->root`'s cell nor the tree: the argument's read and the call's fold on demand fail: one `permission` at the call
// Pre-registered from record 0073 items 11, before any run; one error (UNSURE: a refusal at the argument instead of a verification error, or a `lifetime` beside the `permission` as own_list_store_unheld.c's: the run decides and the header says so)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct set {
  CERASTES_OWNING struct tree *root;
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

void set_clear_unheld(struct set *s)
    CERASTES_REQUIRES(s != NULL)
{
  tree_dispose(s->root);  // <- here
}
