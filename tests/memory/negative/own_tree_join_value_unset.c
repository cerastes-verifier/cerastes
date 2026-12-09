// expect: error uninitialized @ L28
// mode: c23, c++20
// twin: tests/memory/own_tree_join.c
// Pins: 0073 item 8 (the block's rows of a written fold): the new node's `value` is never written: the fold's flag row fails: one `uninitialized` at the `fold`
// Pre-registered from record 0073 item 8, before any run; one error (UNSURE: the category of the written fold's block row)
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
  p->right = rr;
  CERASTES_FOLD(cerastes_owns_block(p));  // <- here
  t->left = p;
}
