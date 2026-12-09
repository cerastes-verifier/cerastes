// expect: rejected cerastes-unsupported_expression @ L39
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_clear.c
// Pins: 0073 item 11 and deviation D-2's sibling (home M8, decision 0069 item 4; Audit B re-read probe m12_macro_in_arg_of_call): an item-11 argument `v->m` spelled through a MACRO body (`#define LEFT(t) ((t)->left)`, `t->left = id(LEFT(t));`) is refused by the reader at that line, naming M8; the same call with the argument written `t->left` is item 11's and verifies
// Pre-registered from record 0073 item 11 and D-2 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one rejection (pinned as it behaves; the probe's message: "an argument of `id`, whose contract holds an instance of a predicate, that is not a constant or an unmarked variable whose address is not taken (M8, decision 0069 item 4)")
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

struct tree *id(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return t;
}

#define LEFT(t) ((t)->left)

void tree_macro_arg(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    t->left = id(LEFT(t));  // <- here
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}
