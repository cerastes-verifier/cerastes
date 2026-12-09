// expect: error leak @ L47
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_store_insert.c
// Pins: 0073 items 11 and 12 (through a holder: the call's result dropped): `tree_insert(s->root, v);` as a statement of its own: the argument's tree went to the callee and the result's instance (`r != NULL`) is held and returned to no one: one `leak` at the closing brace
// Pre-registered from record 0073 items 11 and 12, before any run; one error (UNSURE: whether a non-void call whose result is dropped is a statement of its own for the reader here)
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

struct tree *tree_insert(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  if (t == NULL) {
    struct tree *n = (struct tree *)malloc(sizeof(struct tree));
    if (n == NULL) {
      abort();
    }
    n->left = NULL;
    n->right = NULL;
    n->value = v;
    return n;
  }
  if (v < t->value) {
    t->left = tree_insert(t->left, v);
  } else if (v > t->value) {
    t->right = tree_insert(t->right, v);
  }
  return t;
}

void set_add_dropped(struct set *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  tree_insert(s->root, v);
  free(s);
}  // <- here
