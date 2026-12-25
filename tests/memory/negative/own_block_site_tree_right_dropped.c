// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_tree.c
// Pins: 0071 item 6 (question 1421): `t->right` overwritten and the node folded: that subtree is dropped, and behind the exchange only the leak rows see it (tree)
// Written from Audit E's program p/d8_tree_right_replaced.c (S14 session 2), which ran on the frozen build e1 before this file's first run; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void f(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(t != NULL && cerastes_owns_block(t))
{
  t->right = NULL;
  CERASTES_FOLD(cerastes_owns_block(t));
}
