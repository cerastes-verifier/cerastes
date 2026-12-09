// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 11 and 14 ("Through a holder" inside a loop over holders the body declares): each iteration allocates a `struct set`, stores `tree_new(i)` into `s->root` and disposes it through the holder (`tree_dispose(s->root)`: the reader's local is a variable the loop's body declares, so the predicate loop's holder rule admits it), then frees the holder: nothing is held at the back edge
// Pre-registered from record 0073 items 11 and 14 ("in a loop's body it is a variable that body declares"), before any run; verifies in both modes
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

void g(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct set *s = (struct set *)malloc(sizeof(struct set));
    if (s == NULL) {
      abort();
    }
    s->root = tree_new(i);
    tree_dispose(s->root);
    free(s);
    i++;
  }
}
