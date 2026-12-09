// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose_written.c
// Pins: 0073 item 10 and 'Not built' (home M8) and probe q3a_beside_component: a function's instance measure beside another component of the same `decreases` (`CERASTES_DECREASES(t == NULL || cerastes_owns_block(t), n)`): `unsupported_annotation` at the clause, naming M8
// Pre-registered from record 0073 item 10 and 'Not built' and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one rejection (the probe's message: "an instance measure beside another component of a `decreases` (a measure over a node is alone: M8, record 0073 item 10)")
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_walk(struct tree *t, int n)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_REQUIRES(n >= 0)
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t), n)  // <- here
{
  if (t != NULL) {
    tree_walk(t->left, n);
    tree_walk(t->right, n);
    free(t);
  }
}
