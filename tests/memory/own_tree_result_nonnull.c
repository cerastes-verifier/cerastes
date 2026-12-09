// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 5: the instance over the result in an `ensures`, `(r == NULL || cerastes_owns_block(r)) && r != NULL`, keyed apart from every parameter (`tree_replace` has an instance over `t` and one over `r` in one contract: key -1 against index 0); the leaf's return folds on demand and exempts the returned value from the leak row; the caller receives the unit and `r != NULL` (`a->value = 2` dereferences it with no null test, the inserted `unfold` stands first) and hands it on
// Pre-registered from record 0073 item 5, before any run; verifies in both modes (UNSURE: `tree_replace`'s `requires` and `ensures` both hold an instance, the first over the parameter and the second over the result, in one contract)
#include <cerastes.h>
#include <stdbool.h>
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

struct tree *tree_new(int v)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  n->value = v;
  return n;
}

struct tree *tree_replace(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  tree_dispose(t);
  struct tree *n = tree_new(v);
  return n;
}

int main(void)
{
  struct tree *a = tree_new(1);
  a->value = 2;
  struct tree *b = tree_replace(a, 3);
  tree_dispose(b);
  return 0;
}
