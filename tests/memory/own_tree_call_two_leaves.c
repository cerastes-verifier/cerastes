// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4 and 6: two leaves released by one call whose `requires` holds both sites: four instances over four NULL links at one call, each later instance making its own empty instance first (the null fold), the guarded pair rows passing, the callee freeing both nodes
// Pre-registered from record 0073 items 4 and 6, before any run; verifies in both modes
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
  struct tree *b = tree_leaf(2);
  trees_release_two(a, b);
  return 0;
}
