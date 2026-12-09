// expect: error termination @ L35
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_mutual_mixed_spelling.c
// Pins: 0073 item 10 (one written and one implied measure in a cycle; one call that does not descend): the written `odd` hands `t` itself to the implied `even`: one `termination` at that call
// Pre-registered from record 0073 item 10, before any run; one error First-run correction (question 160): EDG error #3607 (the `cerastes::decreases` attribute must match on the earlier declaration): the forward declaration now carries the same `decreases`; the expect line's number moved with the edited program (the added `decreases` line of the declaration), same statement and tag.
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose_odd(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t));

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
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose_even(t);  // <- here
  }
}
