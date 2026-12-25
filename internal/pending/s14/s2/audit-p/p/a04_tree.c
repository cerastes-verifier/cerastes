#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>
struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};
int tree_max(struct tree *t)
    CERASTES_REQUIRES(t != NULL && (t == NULL || cerastes_owns_block(t)))
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *p = t;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && p != NULL)
  while (p->right != NULL) {
    p = p->right;
  }
  return p->value;
}
bool tree_replace(struct tree *t, int from, int to)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *p = t;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (from == p->value) {
      p->value = to;
      break;
    }
    if (from < p->value) {
      p = p->left;
    } else {
      p = p->right;
    }
  }
  return p != NULL;
}
