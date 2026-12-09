// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 11 and 14 for a holder of a tree: each iteration allocates a `struct forest`, fills `f->root` with a tree made by `tree_new` (item 11's initializer form) and hands the holder to `forest_dispose` by its block site; the fold on demand over the loaded leaf `f->root` (a non-null tree, then a tree disposed by the implied-measure recursion) stands in the loop; nothing is held at the back edge
// Pre-registered from record 0073 items 11 and 14, before any run; the program was reshaped after the first run (a test-writing error, no expect line changed): `tree_dispose(f->root)` and `f->root = tree_new(i)` through a holder (not a node) are refused by item 11's argument/store forms (M8, decision 0069 item 4), so the holder reads its root into a local `t` and disposes it, and the loop creates `t` by `tree_new` (a local's initializer, item 11) and stores it; verifies in both modes (UNSURE: the call's fold on demand over a non-null loaded leaf inside a loop)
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
    forest_dispose(f);
    i++;
  }
}
