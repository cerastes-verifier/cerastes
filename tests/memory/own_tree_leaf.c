// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2, 4, 8 and 12: a tree node made as a leaf (both links NULL: two empty instances, each folded with no row, the sibling row `left == null || left != right` passing), handed over by its block site at the return, released by a callee that requires both children NULL, and `main`
// Pre-registered from record 0073 items 1 to 4, 8 and 12 (the plan's section 2), before any run; verifies in both modes once Part A lands (UNSURE: the guarded unfold before `free(t)` over a site parameter does nothing)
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

int main(void)
{
  struct tree *t = tree_leaf(7);
  tree_release_leaf(t);
  return 0;
}
