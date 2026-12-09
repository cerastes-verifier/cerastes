// expect: error leak @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_adopt_left.c
// Pins: 0073 items 7 and 12 (a weakened precondition): without `t->left == NULL` the store `t->left = c` overwrites a held subtree: the old left tree's instance is held and no longer the leaf's value, so one `leak` at the closing brace
// Pre-registered from record 0073 items 7 and 12, before any run; one error (UNSURE: the instance over a possibly-null old left: the leak row exempts a null one)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_adopt_left(struct tree *t, struct tree *c)
    CERASTES_REQUIRES(cerastes_owns_block(t) && cerastes_owns_block(c))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->left != NULL)
{
  t->left = c;
}  // <- here
