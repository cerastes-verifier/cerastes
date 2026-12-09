// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 10 (a written measure): `CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))` over the parameter whose instance the `requires` holds, alone: the same `decreases PL(p)` as the implied form, met at both calls
// Pre-registered from record 0073 item 10, before any run; verifies in both modes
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
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}
