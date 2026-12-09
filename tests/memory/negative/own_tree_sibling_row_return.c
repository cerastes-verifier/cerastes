// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/own_tree_unfold_inserted.c
// Pins: 0073 item 8 (the sibling row of the fold on demand, at a return; Audit A issue 1 (a), probe E2): `t->right = l` makes both links of the open node `t` point to the same tree `l`, and the return's fold on demand over `t` fails the sibling row `t->left == null || t->left != t->right`: one `permission` at the closing brace ("... while `t->left` and `t->right` point to the same node"); without the row Viper's own fold would fail
// Pre-registered from record 0073 item 8 and the auditor's probe E2 (build/m4.5f5/s1/audit-a-probes/s1.c), before any run; one error First-run correction (question 160): run 4's front end rejected the file (`logical_operand_parentheses`) because the `requires` was written `t == NULL || cerastes_owns_block(t) && t != NULL`; the instance is now parenthesized; no expect line changed.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_share_return(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  struct tree *rr = t->right;
  if (rr == NULL && l != NULL) {
    t->right = l;
  }
}  // <- here
