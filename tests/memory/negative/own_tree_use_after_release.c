// expect: error permission @ L45
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 4 (a site at a call): `tree_touch` after `tree_release_leaf(t)`: the call's `requires` site finds no token for the freed block: one `permission` at the call
// Pre-registered from record 0073 item 4 by the pattern of own_list_stack_use_after_dispose.c, before any run; one error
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

void tree_touch(struct tree *t, int v)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->value == v)
{
  t->value = v;
}

int main(void)
{
  struct tree *t = tree_leaf(1);
  tree_release_leaf(t);
  tree_touch(t, 2);  // <- here
  return 0;
}
