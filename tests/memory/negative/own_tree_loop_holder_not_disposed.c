// expect: error leak @ L62
// mode: c23, c++20
// twin: tests/memory/own_tree_loop_holder_per_iteration.c
// Pins: 0073 item 14 for a holder of a tree: the holder is created and filled and never handed over: one `leak` at the body's closing brace
// Pre-registered from record 0073 item 14, before any run; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct forest {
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

void forest_dispose(struct forest *f)
    CERASTES_REQUIRES(cerastes_owns_block(f))
{
  struct tree *t = f->root;
  tree_dispose(t);
  free(f);
}

void g(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct forest *f = (struct forest *)malloc(sizeof(struct forest));
    if (f == NULL) {
      abort();
    }
    struct tree *t = tree_new(i);
    f->root = t;
    i++;
  }  // <- here
}
