// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11 ("Through a holder" for a LOCAL holder whose address is not taken): `main` makes a set with `set_new` (a block site from the `ensures`, `r->root == NULL`), stores `tree_new(1)` into `s->root` and disposes it through the holder, then frees the holder: the holder `s` is a local, unmarked
// Pre-registered from record 0073 items 11 (a parameter, or a local whose address is not taken), before any run; verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct set {
  CERASTES_OWNING struct tree *root;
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

struct set *set_new(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->root == NULL)
{
  struct set *s = (struct set *)malloc(sizeof(struct set));
  if (s == NULL) {
    abort();
  }
  s->root = NULL;
  return s;
}

int main(void)
{
  struct set *s = set_new();
  s->root = tree_new(1);
  tree_dispose(s->root);
  free(s);
  return 0;
}
