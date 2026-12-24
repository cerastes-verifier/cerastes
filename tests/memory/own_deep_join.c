// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17: two new nodes, one under the other, joining two subtrees at two levels; the pair of instances in `requires` are two different trees
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *join(struct tree *a, struct tree *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  struct tree *y = (struct tree *)malloc(sizeof(struct tree));
  if (y == NULL) {
    abort();
  }
  y->left = a;
  y->right = NULL;
  y->value = 1;
  t->left = y;
  t->right = b;
  t->value = 2;
  return t;
}
