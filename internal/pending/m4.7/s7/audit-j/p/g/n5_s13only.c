#include "j.h"
int w(struct node *list, int n)
    CERASTES_REQUIRES(nodes(list) && nodes_count(list) == n)
{
  struct tn *t = mkt();
  (void)n;
  int got = 0;
  if (t != NULL && t->left != NULL && t->right != NULL) {
    if (t->left->right != NULL) {
      got = t->left->right->value;
      t->right->value = got;
    }
  }
  int i = 1;
  nodes_dispose(list);
  if (t != NULL && t->left != NULL) {
    t->left->value = i;
    CERASTES_CHECK(i == t->left->value);
  }
  tn_free(t);
  return got;
}
int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  push(&a, 1);
  return w(a, 1);
}
