// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 5 (the result instance with NO comparison beside it): `tree_maybe` returns NULL (the fold on demand over a null result makes the empty instance) or a leaf; the caller may not dereference the result without the null test; it tests it, writes through it in the branch, and hands it to `tree_dispose` open or closed
// Pre-registered from record 0073 item 5, before any run; verifies in both modes (UNSURE: the call's fold on demand over `t` after a branch that opened it)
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

struct tree *tree_maybe(int make)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  if (make == 0) {
    return NULL;
  }
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  n->value = make;
  return n;
}

int main(void)
{
  struct tree *t = tree_maybe(1);
  if (t != NULL) {
    t->value = 5;
  }
  tree_dispose(t);
  return 0;
}
