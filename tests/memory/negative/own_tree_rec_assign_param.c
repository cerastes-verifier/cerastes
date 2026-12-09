// expect: error termination @ L31
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10 and probe q1b_assign_param (c23): the parameter is reassigned to an unknown tree (`t = mk(1)`) and the function calls itself on it: the measure is over the ENTRY value of `t`, so the call is not smaller: one `termination` at the call
// Pre-registered from record 0073 item 10 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error (the probe ran in c23 only: UNSURE for c++20)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *mk(int k)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  (void)k;
  return NULL;
}

void tree_reassign(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_reassign(t->left);
    tree_reassign(t->right);
    free(t);
    t = mk(1);
    tree_reassign(t);  // <- here
  }
}
