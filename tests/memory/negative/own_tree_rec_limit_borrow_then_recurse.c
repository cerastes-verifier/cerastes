// expect: error termination @ L30
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10, LISTED LIMIT (fail closed, pinned as it behaves, a listed limit, home M8: the nested fact is per snapshot) and probe q1i_borrow_then_recurse: `tree_peek(t->left); f(t->left);` the borrowing call hands the subtree back as a NEW instance that the measure's nested fact does not reach, so the recursive call on it reports `termination` although it descends in C: a false alarm
// Pre-registered from record 0073 item 10, the listed limit and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_peek(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  (void)t;
  return 0;
}

void tree_peek_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    int b = tree_peek(t->left);
    (void)b;
    tree_peek_dispose(t->left);  // <- here
    tree_peek_dispose(t->right);
    free(t);
  }
}
