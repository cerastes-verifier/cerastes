// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/own_tree_adopt_left.c
// Pins: 0073 items 4 and 12 (closes the mutation group of the last conjunct `t->left != NULL` of the `ensures`): `tree_adopt_left` promises a non-null left but never stores `c`: the `postcondition` at the closing brace and the `leak` of `c`'s block, both there
// Pre-registered from record 0073 items 4 and 12 and the mutation lane's owed group, before any run; First-run correction (question 160): the build reports only the `postcondition` at the closing brace (the leak of `c`'s block is not reported beside it); the expectation lost its `leak` line.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_adopt_left(struct tree *t, struct tree *c)
    CERASTES_REQUIRES(cerastes_owns_block(t) && t->left == NULL && cerastes_owns_block(c))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->left != NULL)
{
  (void)t;
  (void)c;
}  // <- here
