// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/own_block_site_result_tree.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the exchange gives the node's cells and no fact about their values: the call may have written the root's value
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_touch([[maybe_unused]] struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
}

struct tree *tree_through(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && r->value == 1)
{
  tree_touch(t);
  return t;
}
