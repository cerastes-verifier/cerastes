// expect: error leak @ L58
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_assign_local.c
// Pins: 0073 items 11 and 12: the assigned result is never disposed: one `leak` at the closing brace
// Pre-registered from record 0073 items 11 and 12, before any run; one error First-run correction (question 160): the run showed EDG's C++ warning #550-D (a variable set but never used, which `(void)` does not silence in that mode); `n` is now tested (`if (n == NULL) { abort(); }`), and the expect line's number moved with the edited program (same statement, same tag).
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

void tree_grow_dispose(struct tree *t, int v)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  struct tree *n = NULL;
  n = tree_insert(t->left, v);
  if (n == NULL) {
    abort();
  }
  tree_dispose(t->right);
  free(t);
}  // <- here
