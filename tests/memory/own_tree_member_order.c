// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 1: the node test reads the front end's field lists, so it holds in any declaration order and with a forward declaration: the members are declared `value`, then `right`, then `left`, and the structure is forward-declared; the leaf, its release and `main` are those of own_tree_leaf.c
// Pre-registered from record 0073 item 1, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree;

struct tree {
  int value;
  CERASTES_OWNING struct tree *right;
  CERASTES_OWNING struct tree *left;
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
  struct tree *t = tree_leaf(3);
  tree_release_leaf(t);
  return 0;
}
