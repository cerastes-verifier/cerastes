// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/own_walk_tree_search.c
// Pins: 0077 item 5, the link row with two links: a descent that passes two nodes in one iteration on one arm of the `if`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

bool tree_contains(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (v == t->value) {
      return true;
    }
    if (v < t->value) {
      t = t->left;
      if (t != NULL) {
        t = t->left;
      }
    } else {
      t = t->right;
    }
  }  // <- here
  return false;
}
