// expect: error leak @ L31
// mode: c23, c++20
// timeout: 2640
// twin: tests/memory/own_walk_tree_left_value.c
// Pins: 0077 item 5, the link row: the passed node no longer points to the next cursor: a descent that passes two nodes in one iteration, below a node whose other child it opened
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
// Long tier (S14, question 1420 not taken): 1310 s in c23 on clang4, 4 runs at a time (2026-12-26); 368 s in c23 on the workstation; tests/memory holds the positive and a fast twin of it
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_right_spine_hits(struct tree *t, int x)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  int hits = 0;
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (t->left != NULL && t->left->value == x) {
      hits = 1;
    }
    t = t->right;
    if (t != NULL) {
      t = t->right;
    }
  }  // <- here
  return hits;
}
