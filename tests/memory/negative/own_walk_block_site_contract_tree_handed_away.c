// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/own_walk_block_site_contract_tree.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the tree is disposed behind the walk, before the end's rows
// Pre-registered from record 0071 item 6 (S14 session 2), before this file's first run on a build with the rule; an outcome is a prediction
#include <cerastes.h>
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

void tree_zero_root(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(t != NULL && cerastes_owns_block(t))
{
  struct tree *n = t;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->left;
  }
  tree_dispose(t);
}
