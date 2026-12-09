// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_tree_join.c
// Pins: 0073 item 8 (the sibling row): the node `p` gets the one tree `l` as both children and is folded by a written `fold`: the sibling row `p->left == null || p->left != p->right` fails: one `permission` at the `fold` ("... while `p->left` and `p->right` point to the same node"); without the row Viper's own fold would fail
// Pre-registered from record 0073 item 8, before any run; one error (UNSURE: the line is the written fold's)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_graft(struct tree *t, struct tree *l, struct tree *rr)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL && (l == NULL || cerastes_owns_block(l)) && l != NULL && (rr == NULL || cerastes_owns_block(rr)) && rr != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t->left != NULL) {
    abort();
  }
  struct tree *p = (struct tree *)malloc(sizeof(struct tree));
  if (p == NULL) {
    abort();
  }
  p->left = l;
  p->right = l;
  p->value = 0;
  CERASTES_FOLD(cerastes_owns_block(p));  // <- here
  t->left = p;
}
