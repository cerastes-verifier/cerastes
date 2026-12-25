// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_tree.c
// Pins: 0071 item 6: two sites, `h` and the node `h->left` points to (tree): the second exchange opens `q`, and the list behind `h` is no longer there
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void two_sites(struct tree *h, struct tree *q)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && h->left == q && q != NULL)
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && q != NULL && cerastes_owns_block(q))
{
  CERASTES_FOLD(cerastes_owns_block(h));
}
