// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_tree_site_touch.c
// Pins: 0073 item 6 (the pair row at a call, between the instances over a site's two links; Audit A probe E6; closes the owed group of the row `t->left == null || t->left != t->right` at a call): `t->right = t->left` makes both links the same non-null tree and `tree_touch(t, 1)` hands the site over: one `permission` at the call ("passes the same pointer for the tree `t->left` owns and the tree `t->right` owns to `tree_touch`, which needs both, but they may be the same object")
// Pre-registered from record 0073 item 6, the auditor's probe E6 and the mutation lane's owed group, before any run; UNSURE: the errors after the call (the store of NULL into `right` drops a tree held twice)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_touch(struct tree *t, int v)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->value == v)
{
  t->value = v;
}

void tree_share_call_site(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t) && t->right == NULL && t->left != NULL)
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  t->right = t->left;
  tree_touch(t, 1);  // <- here
  t->right = NULL;
}
