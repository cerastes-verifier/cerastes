// expect: error termination @ L33
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10 and probe q1c2_written_back (both modes; KEEP: it guards Silicon keying the measure on more than the address): a subtree is grown by one node IN PLACE (`l->left = n`, `n` folded around `l`'s old left) and folded back, then the function recurses on it: the address is the same and the tree is bigger, so a measure keyed on the address alone would verify a recursion that may never end: one `termination` at the call
// Pre-registered from record 0073 item 10 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_grow_spin(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    struct tree *l = t->left;
    if (l != NULL) {
      struct tree *n = (struct tree *)malloc(sizeof(struct tree));
      if (n == NULL) {
        abort();
      }
      struct tree *ll = l->left;
      n->left = ll;
      n->right = NULL;
      n->value = 0;
      CERASTES_FOLD(cerastes_owns_block(n));
      l->left = n;
    }
    tree_grow_spin(l);  // <- here
    tree_grow_spin(t->right);
    free(t);
  }
}
