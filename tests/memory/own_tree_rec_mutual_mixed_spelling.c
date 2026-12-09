// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 10: a cycle whose functions all take instance measures, one WRITTEN (`odd`) and one IMPLIED (`even`), is one kind of measure and verifies: the reader puts both into `decreases_` before the missing-measure rule runs
// Pre-registered from record 0073 item 10, before any run; verifies in both modes First-run correction (question 160): EDG error #3607 (the `cerastes::decreases` attribute must match on the earlier declaration): the forward declaration now carries the same `decreases`; no expect line changed.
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
    tree_dispose_even(t->left);
    tree_dispose_even(t->right);
    free(t);
  }
}
