// expect: error termination @ L27
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_contains.c
// Pins: 0073 item 10 (a borrowing recursion that does not descend): `tree_contains`'s left arm calls it on `t` itself: one `termination` at that call; the right arm still descends
// Pre-registered from record 0073 item 10, before any run; one error
#include <cerastes.h>
#include <stdbool.h>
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
  if (t == NULL) {
    return false;
  }
  if (v == t->value) {
    return true;
  }
  if (v < t->value) {
    bool in_left = tree_contains(t, v);  // <- here
    return in_left;
  }
  struct tree *r = t->right;
  bool in_right = tree_contains(r, v);
  return in_right;
}
