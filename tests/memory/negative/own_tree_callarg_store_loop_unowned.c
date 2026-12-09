// expect: error permission @ L40
// expect: error lifetime @ L40
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_store_loop.c
// Pins: 0073 items 7 and 11 (the store form inside a loop, its value rule failing): `tree_clear` promises nothing about its result: the store in the body is one `permission` at the store, as outside a loop
// Pre-registered from record 0073 items 7 and 11, before any run; one error (UNSURE: as own_tree_callarg_clear_unowned.c, a `lifetime` error at the same line; and the loop's back edge adds nothing) First-run correction (question 160): as own_tree_callarg_clear_unowned.c, one `lifetime` error beside the `permission` at the store, one cause; one `lifetime` expect line was added.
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

void tree_spine_free(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    struct tree *next = t->right;
    t->left = tree_clear(t->left);  // <- here
    free(t);
    t = next;
  }
}
