// expect: verified
// expect: native-ok
// mode: c23, c++20
// timeout: 1080
// Pins: 0077 item 5 (cold read, finding 2): a `return` in a kept walk inside a kept walk: the inner give-back, then the outer step, in the landing
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
// Long tier (S14, question 1420 not taken): 525 s in c++20 on clang4, 4 runs at a time (2026-12-26); 112 s in c23 on the workstation, its twin 303 s; the small form is tests/memory/own_walk_return_in_sublist_walk.c
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

bool tree_left_spines_have(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    struct tree *u = t->left;
    CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
    while (u != NULL) {
      if (u->value == v) {
        return true;
      }
      u = u->left;
    }
    t = t->right;
  }
  return false;
}
