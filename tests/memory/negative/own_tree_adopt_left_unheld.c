// expect: error permission @ L22
// expect: error lifetime @ L22
// expect: error permission @ L23
// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/own_tree_adopt_left.c
// Pins: 0073 item 7 (the store's value rule): `c` is not held by the function (the `requires` drops its site): storing it into `t->left` is neither the start of a block the function holds nor a tree it holds: `permission` at the store, and the use of the unowned pointer is `lifetime`
// Pre-registered from record 0073 item 7 by the pattern of own_list_store_unheld.c, before any run; UNSURE: the pair of errors (the list twin reports `permission` and `lifetime` at the store) First-run correction (question 160): besides the store's `permission` and `lifetime` the build reports two `permission` errors at the closing brace (the unheld `c` may be the same object as `t->right`, and `t->left` may share a block with the site of `t`): the same cause; two expect lines were added and the lines moved.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_adopt_left(struct tree *t, struct tree *c)
    CERASTES_REQUIRES(cerastes_owns_block(t) && t->left == NULL)
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  t->left = c;  // <- here
}  // <- here
