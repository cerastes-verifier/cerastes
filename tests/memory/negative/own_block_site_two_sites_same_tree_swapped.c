// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_tree.c
// Pins: 0071 item 6: the same with the site of `q` first: `q` is inside the list of `h` and is not opened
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
    CERASTES_ENSURES(q != NULL && cerastes_owns_block(q) && h != NULL && cerastes_owns_block(h))
{
  CERASTES_FOLD(cerastes_owns_block(h));
}
