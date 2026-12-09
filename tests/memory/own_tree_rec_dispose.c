// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 10 and 11 (the consumer's `tree_dispose`, S59 (r)): `tree_dispose(t->left); tree_dispose(t->right); free(t);` is item 11's argument form twice (a local the reader makes takes each link); the implied measure over the one instance of the `requires` is met at both calls (the nested fact from the inserted `unfold`); `free(t)` finds the block whole and nothing is left over; a function in a recursion cycle gets `decreases PL(p)`
// Pre-registered from record 0073 items 10 and 11 and port.md (T), before any run; verifies in both modes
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
