// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/own_tree_unfold_inserted.c
// Pins: 0073 item 8 (the sibling row of the fold on demand, at a call; Audit A issue 1 (a)): the same shared child, then `tree_noop(t)`, whose `requires` needs the tree `t` owns: the call's fold on demand over the open node `t` fails the sibling row: one `permission` at the call
// Pre-registered from record 0073 item 8 and the auditor's probe E2, before any run; one error (UNSURE: whether the call's other rows add a second error at the call) First-run correction (question 160): run 4's front end rejected the file (`logical_operand_parentheses`) because the `requires` was written `t == NULL || cerastes_owns_block(t) && t != NULL`; the instance is now parenthesized; no expect line changed.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_noop(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  (void)t;
}

void tree_share_call(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  struct tree *rr = t->right;
  if (rr == NULL && l != NULL) {
    t->right = l;
    tree_noop(t);  // <- here
  }
}
