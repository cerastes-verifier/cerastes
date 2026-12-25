// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_tree.c
// Pins: 0071 item 6 (question 1421): two nodes opened and a site over a third below them: the separation row of the fold on demand (tree)
// Written from Audit E's program p4/y4_tree_deep_h_r.c (S14 session 2), which ran on the frozen build e1 before this file's first run; the line is that of the `return`, set after the first run on e2
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *f(struct tree *h)
    CERASTES_REQUIRES(cerastes_owns_block(h) && h->right != NULL)
    CERASTES_ENSURES(r, h != NULL && cerastes_owns_block(h) && r != NULL && cerastes_owns_block(r))
{
  struct tree *m = h->right;
  if (m->left == NULL) {
    abort();
  }
  return m->left;
}
