// expect: error postcondition @ L39
// mode: c23, c++20
// twin: tests/memory/own_tree_one_child.c
// Pins: 0073 item 4 (a strengthened postcondition): `tree_with_left` promises `r->right != NULL` but stores NULL there: one `postcondition` at the return
// Pre-registered from record 0073 items 4 and 7, before any run; one error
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

struct tree *tree_with_left(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left != NULL && r->right != NULL)
{
  struct tree *c = tree_leaf(value);
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = c;
  t->right = NULL;
  t->value = value;
  return t;  // <- here
}
