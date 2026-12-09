// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 5, 7, 8, 10 and 11 (the consumer's `tree_insert`, port.md (T), S59 (r)): the `requires` is the tree instance over `t` (a null `t` makes the empty instance), the `ensures` the instance over the result with `r != NULL` beside it, keyed apart from `t`; `return n` folds the fresh leaf on demand (two empty instances) and exempts it from the leak row; `t->left = tree_insert(t->left, v)` is item 11's store form (a local the reader makes takes `t->left`; the store passes the value rule by its second disjunct); `return t` folds `t` back on demand (the sibling row holds: two subtrees are two liveness cells); the measure is IMPLIED (the one instance of the `requires`), Silicon checks it at both recursive calls with the nested fact from the inserted `unfold` of `t`
// Pre-registered from record 0073 items 5, 10 and 11 and port.md (T) (S59 (r): verifies with no import, 11 to 20 s), before any run; verifies in both modes (UNSURE: whether the `else if` arm's call, after the first arm's store, keeps the nested fact the second call needs: the two arms are separate paths)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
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
