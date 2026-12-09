// expect: error leak @ L38
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_store_new.c
// Pins: 0073 items 7, 11 and 12 (a store through a holder that does not hand the old tree to anyone): `set_replace` stores `tree_new(v)` into `s->root` without disposing the old tree: the old tree's instance is held and no longer the leaf's value: one `leak` at the closing brace
// Pre-registered from record 0073 items 7, 11 and 12, before any run; one error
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

void set_replace(struct set *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->root = tree_new(v);
}  // <- here
