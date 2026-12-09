// expect: error termination @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_both_trees.c
// Pins: 0073 item 10 and probe q1d_other_tree: the measure is over `t` and the call hands over `u` first: `g(u, t)` recurses on the OTHER tree, which the measure of `t` does not bound: one `termination` at the call (the probe's own leaks are gone: both trees are consumed by the call)
// Pre-registered from record 0073 item 10 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_swap_call(struct tree *t, struct tree *u)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && (u == NULL || cerastes_owns_block(u)))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  tree_swap_call(u, t);  // <- here
}
