// expect: rejected cerastes-unsupported_annotation @ L28
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose_written.c
// Pins: 0073 item 10 and deviation D-1 (home M8): a WRITTEN `CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))` on a function in no recursion cycle is refused (a function in no cycle gets no measure): `unsupported_annotation` at the clause, naming M8
// Pre-registered from record 0073 item 10 and deviation D-1, before any run; one rejection (UNSURE: the tag and the line are the orchestrator's: `unsupported_annotation` at the clause)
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

void tree_free_once(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))  // <- here
{
  tree_dispose(t);
}
