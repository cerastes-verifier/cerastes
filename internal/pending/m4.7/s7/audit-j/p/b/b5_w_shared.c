#include "j.h"
int walk(struct tn *t, int d)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= d && d <= 50)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
    CERASTES_DECREASES(d)
{
  if (t == NULL || d == 0) {
    return 0;
  }
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  int i = 0;
  if (t->left != NULL && t->left->right != NULL) {
    t->left->right->value = d;
    if (t->right == NULL) {
      t->right = t->left->right;
    }
  }
  CERASTES_INVARIANT(nodes(x) && 0 <= i && i <= d && nodes_count(x) == i)
  CERASTES_DECREASES(d - i)
  while (i < d) {
    push(&x, i);
    ++i;
  }
  walk(t->left, d - 1);
  walk(t->right, d - 1);
  dispose_ref(&x);
  return 1;
}
int main(void)
{
  struct tn *t = mkt();
  walk(t, 3);
  tn_free(t);
  return 0;
}
