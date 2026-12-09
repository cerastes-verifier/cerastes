// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/own_tree_call_two_leaves.c
// Pins: 0073 items 4 and 6 (a site's sibling leaves at a call): one leaf passed for both sites of `trees_release_two`: the second site's held row fails after the first consumed the block: one `permission` at the call
// Pre-registered from record 0073 items 4 and 6, before any run; one error (UNSURE: as own_tree_site_same_twice.c)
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

void trees_release_two(struct tree *a, struct tree *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->left == NULL && a->right == NULL && b->left == NULL && b->right == NULL)
{
  free(a);
  free(b);
}

int main(void)
{
  struct tree *a = tree_leaf(1);
  trees_release_two(a, a);  // <- here
  return 0;
}
