// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/own_walk_tree_left_value.c
// Pins: 0077 item 5 (table T-P): the walk that reads `t->left->value` without the test that the left child is there; the two-node twin of this positive is in tests/long/memory
// Registered from record 0077 (S14) when the slow tree walks were given faster twins: the category and the line written before its first run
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
    if (t->left->value == x) {
      hits = 1;
    }
    t = t->right;
  }
  return hits;
}
