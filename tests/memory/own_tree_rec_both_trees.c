// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 10 (a written measure beside a SECOND instance of the `requires`, which the reader accepts: the measure is over `t` alone, `u` is carried along and handed to the first call, then NULL to the second): both calls descend in `t`; every path disposes `u`
// Pre-registered from record 0073 item 10 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; verifies in both modes (UNSURE: two instances in one `requires` and in each call, the pair rows with `NULL` as the second tree)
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

void tree_both(struct tree *t, struct tree *u)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && (u == NULL || cerastes_owns_block(u)))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) {
    tree_dispose(u);
    return;
  }
  tree_both(t->left, u);
  tree_both(t->right, NULL);
  free(t);
}
