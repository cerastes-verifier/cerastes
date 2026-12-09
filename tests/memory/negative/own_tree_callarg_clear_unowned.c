// expect: error permission @ L37
// expect: error lifetime @ L37
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_clear.c
// Pins: 0073 items 7 and 11 (the store's value rule fails): the `ensures` that made the result null is gone: `t->left = tree_clear(t->left);` stores an unconstrained pointer the function neither holds as a block nor as a tree: one `permission` at the store ("owning field `t->left` receives a pointer that is neither ..."); the rest of the function frees what it holds
// Pre-registered from record 0073 items 7 and 11, before any run; one error (UNSURE: a `lifetime` error at the store as well, as own_list_store_unheld.c reported for an unheld parameter: if the first run shows it, a second expect line at the same line) First-run correction (question 160): the run reported, at the store, one `lifetime` error ("uses the pointer after the object it points to may have ended") beside the `permission`, one cause (the stored result is unowned), as own_list_store_unheld.c; one `lifetime` expect line was added.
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

struct tree *tree_clear(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  tree_dispose(t);
  return NULL;
}

void tree_reset_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  t->left = tree_clear(t->left);  // <- here
  tree_dispose(t->right);
  free(t);
}
