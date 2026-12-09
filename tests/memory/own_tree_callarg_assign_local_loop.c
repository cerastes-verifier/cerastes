// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 11 inside a loop, the assignment form: `n = tree_insert(t->left, v);` with `n` declared in the loop's body (the holder rule admits it) and the reader's local for `t->left` declared at the statement; the result is disposed in the same iteration; the measure is implied (the right spine gets shorter)
// Pre-registered from record 0073 item 11 (the orchestrator's addition 1), before any run; verifies in both modes (UNSURE: two locals of the body, one the program's and one the reader's, as holders of two instances in one iteration)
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

void tree_spine_grow(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    struct tree *next = t->right;
    struct tree *n = NULL;
    n = tree_insert(t->left, v);
    tree_dispose(n);
    free(t);
    t = next;
  }
}
