// expect: error leak @ L31
// mode: c23, c++20
// timeout: 2280
// twin: tests/long/memory/own_walk_return_in_inner_walk.c
// Pins: 0077 item 5, the link row: the passed node no longer points to the next cursor, at a jump: the inner walk passes two nodes before a `return` that leaves both walks
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 5: the rows at a jump are reported at the jump
// Long tier (S14, question 1420 not taken): 1136 s in c++20 on clang4, 4 runs at a time (2026-12-26); 303 s in c23 on the workstation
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
        u = u->left;
        if (u != NULL) {
          u = u->left;
        }
        return true;  // <- here
      }
      u = u->left;
    }
    t = t->right;
  }
  return false;
}
