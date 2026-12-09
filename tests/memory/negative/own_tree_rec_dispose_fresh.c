// expect: error termination @ L37
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10 and S59 (r) (`tree_fresh`): a recursive call on a freshly allocated node (a tree that is not smaller than `t`'s, before any `unfold`): one `termination` at the call; `tree_dispose(t)` (a function outside the recursion's component, so no check) hands `t` on
// Pre-registered from record 0073 item 10, before any run; one error (UNSURE: the call to `tree_dispose` carries no `termination` check: it is not in the cycle)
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

void tree_fresh(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    struct tree *n = (struct tree *)malloc(sizeof(struct tree));
    if (n == NULL) {
      abort();
    }
    n->left = NULL;
    n->right = NULL;
    n->value = 0;
    tree_fresh(n);  // <- here
    tree_dispose(t);
  }
}
