// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose_written.c
// Pins: 0073 item 10 and 'Not built' (home M8) and probe q3b_two_decreases: a written instance measure FOLLOWED by an integer `decreases` on the same function: `unsupported_annotation` at the instance clause, naming M8 ("an instance measure beside another `decreases` of the function")
// Pre-registered from record 0073 item 10 and 'Not built' and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one rejection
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
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))  // <- here
    CERASTES_DECREASES(n)
{
  if (t != NULL) {
    tree_walk(t->left, n);
    tree_walk(t->right, n);
    free(t);
  }
}
