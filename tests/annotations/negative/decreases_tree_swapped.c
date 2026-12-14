// expect: error termination @ L35
// expect: error termination @ L29
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_both_trees.c
// Pins: 0074 item 20 (P91 (c)): `tree_both(u, t->left)` for `tree_both(t->left, u)`: the swapped call hands the other tree over in the measured position: the mapped `termination` at that call (L35); once that check has failed Silicon goes on and reports `predicateinstance.no.access` ("Accessing predicate instance might fail") at the measure's line for the later, correct recursive call, which record 0074 item 20's second row maps to `termination` at the measure (L29); exit 1 (exit 3 "not a known kind" before item 20); what that row's text names as the cause is pinned by tests/viper-smoke/termination_instance_method.vpr
// Pre-registered from record 0074 item 20 and P3_both_swapped.c (internal/pending/m4.5f5/s4/probes/), before any run: two errors, the call and the measure
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

void tree_both(struct tree *t, struct tree *u)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && (u == NULL || cerastes_owns_block(u)))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) {
    tree_dispose(u);
    return;
  }
  tree_both(u, t->left);  // <- here
  tree_both(t->right, NULL);
  free(t);
}
