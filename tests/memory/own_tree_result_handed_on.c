// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 5 (a result received and handed on): `tree_forward` receives the instance of `tree_new`'s result (the stronger `r != NULL` forgotten into the plain instance) and returns it: the returned value is exempt from the leak row; `tree_pass` hands a parameter's instance on as the result's (the fold on demand at the return finds the unit held); `main` receives and passes each on
// Pre-registered from record 0073 item 5, before any run; verifies in both modes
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

struct tree *tree_forward(int v)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct tree *n = tree_new(v);
  return n;
}

struct tree *tree_pass(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return t;
}

int main(void)
{
  struct tree *a = tree_forward(1);
  struct tree *b = tree_pass(a);
  tree_dispose(b);
  return 0;
}
