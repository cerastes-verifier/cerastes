// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2 and 4 (Audit AL-2: a holder of two node types had no test): `struct both` owns a list (`items`, nodes of `struct node`) and a tree (`root`, nodes of `struct tree`); its block site covers each link leaf with the instance of that leaf's pointee predicate, in member order, two predicates in one clause list; `both_new` gives an empty holder, `both_put_leaf` stores a fresh tree leaf into `root`, `both_release_empty` frees an empty holder, and `main` makes and releases one
// Pre-registered from record 0073 items 2 and 4 and the AL-2 re-read's probe (build/m4.5f5/s1/audit-al2-scratch/c/pmixed.c), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct both {
  CERASTES_OWNING struct node *items;
  CERASTES_OWNING struct tree *root;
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

struct both *both_new(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->items == NULL && r->root == NULL)
{
  struct both *b = (struct both *)malloc(sizeof(struct both));
  if (b == NULL) {
    abort();
  }
  b->items = NULL;
  b->root = NULL;
  return b;
}

void both_put_leaf(struct both *b, int value)
    CERASTES_REQUIRES(cerastes_owns_block(b) && b->root == NULL)
    CERASTES_ENSURES(cerastes_owns_block(b) && b->root != NULL)
{
  struct tree *t = tree_leaf(value);
  b->root = t;
}

void both_release_empty(struct both *b)
    CERASTES_REQUIRES(cerastes_owns_block(b) && b->items == NULL && b->root == NULL)
{
  free(b);
}

int main(void)
{
  struct both *b = both_new();
  both_release_empty(b);
  return 0;
}
