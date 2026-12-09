// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11 (the store form) and item 7: `t->left = tree_clear(t->left);` is `tree_clear` called on a local the reader makes (initialized from `t->left` before the call) and then the store of its result; the store passes the value rule because the call's postcondition `r == NULL` makes the stored value null (a null store takes no row); the unit of the old left subtree went to the callee; `tree_dispose(t->right)` is the argument form; `free(t)` finds the block whole
// Pre-registered from record 0073 items 7 and 11 (question 566), before any run; verifies in both modes (UNSURE: `CERASTES_ENSURES(r, r == NULL)`, a comparison with no instance in the `ensures` of a function whose `requires` holds one: the record says a comparison may stand BESIDE an instance, so this may be refused: if it is, the first run shows the tag and this file and its twin change to `r == NULL || cerastes_owns_block(r)` with a `tree_dispose(t->left)`)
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
    CERASTES_ENSURES(r, r == NULL)
{
  tree_dispose(t);
  return NULL;
}

void tree_reset_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  t->left = tree_clear(t->left);
  tree_dispose(t->right);
  free(t);
}
