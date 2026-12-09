// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11's store form inside a loop (the local is declared at the statement it rewrites, in the loop's body, where the predicate loop's holder rule expects one): every node of the right spine gets its left subtree cleared by `tree_clear` and is freed; the measure is implied (the tree `t` owns gets smaller as `t = next`)
// Pre-registered from record 0073 items 10 and 11, before any run; verifies in both modes (UNSURE: the call and the store in one loop body beside the load of `t->right`)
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

void tree_spine_free(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    struct tree *next = t->right;
    t->left = tree_clear(t->left);
    free(t);
    t = next;
  }
}
