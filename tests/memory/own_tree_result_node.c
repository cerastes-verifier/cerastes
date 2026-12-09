// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 5, 6 and 8: two instances over two parameters (item 6's relaxed pair row: `tree_node(NULL, NULL, 1)` holds two empty instances and verifies, the second instance's null fold) and one over the result; `n->left = a` and `n->right = b` pass the value rule by the held instances; the return's fold on demand over `n` holds the sibling row (the two subtrees are distinct: the pair row of the clause list); `main` builds a tree of three from distinct trees and disposes it
// Pre-registered from record 0073 items 5, 6 and 8, before any run; verifies in both modes (UNSURE: the sibling row at the return when `a` and `b` are the two entry instances)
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

struct tree *tree_node(struct tree *a, struct tree *b, int v)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES(res, (res == NULL || cerastes_owns_block(res)) && res != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = a;
  n->right = b;
  n->value = v;
  return n;
}

int main(void)
{
  struct tree *x = tree_node(NULL, NULL, 1);
  struct tree *y = tree_node(NULL, NULL, 2);
  struct tree *z = tree_node(x, y, 3);
  tree_dispose(z);
  return 0;
}
