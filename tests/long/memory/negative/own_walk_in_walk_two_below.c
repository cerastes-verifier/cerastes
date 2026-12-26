// expect: error leak @ L34
// mode: c23, c++20
// timeout: 3600
// twin: tests/long/memory/own_walk_in_walk_other_subtree.c
// Pins: 0077 items 5 and 9, the link row: the passed node no longer points to the next cursor: the inner walk of a walk inside a walk passes two nodes in one iteration
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
// Long tier (S14, question 1420 not taken): 1833 s in c23 on clang4, 4 runs at a time (2026-12-26), the limit is the harness's maximum; 474 s in c23 on the workstation
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_count_left_spines(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (t == NULL || cerastes_owns_block(t)) && 0 <= r)
{
  int k = 0;
  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 1000)
  while (t != NULL) {
    struct tree *u = t->left;
    CERASTES_INVARIANT((u == NULL || cerastes_owns_block(u)) && 0 <= k && k <= 1000)
    while (u != NULL) {
      if (k < 1000) {
        k++;
      }
      u = u->left;
      if (u != NULL) {
        u = u->left;
      }
    }  // <- here
    t = t->right;
  }
  return k;
}
