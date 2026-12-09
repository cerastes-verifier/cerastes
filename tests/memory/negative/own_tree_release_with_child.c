// expect: error precondition @ L51
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 4 (a site at a call): `tree_release_leaf` requires both children NULL; the tree handed to it has a left child (`tree_with_left`'s postcondition says so): one `precondition` at the call
// Pre-registered from record 0073 item 4, before any run; one error (UNSURE: no second error from the call's rows: the hand-over's instances are held)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->right = NULL;
  t->value = value;
  return t;
}

void tree_release_leaf(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t) && t->left == NULL && t->right == NULL)
{
  free(t);
}

struct tree *tree_with_left(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left != NULL && r->right == NULL)
{
  struct tree *c = tree_leaf(value);
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = c;
  t->right = NULL;
  t->value = value;
  return t;
}

void drop_with_child(void)
{
  struct tree *t = tree_with_left(1);
  tree_release_leaf(t);  // <- here
}
