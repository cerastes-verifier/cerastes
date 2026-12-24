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
  struct node *cur = list;
  struct node *out = NULL;
  CERASTES_FOLD(nodes(out));
  int i = 0;
  CERASTES_INVARIANT(nodes(cur) && nodes(out) && 0 <= i && i <= n && nodes_count(cur) == n - i && nodes_count(out) == i)
  CERASTES_DECREASES(nodes_count(cur))
  while (cur != NULL) {
    CERASTES_UNFOLD(nodes(cur));
    struct node *next = cur->next;
    push(&out, cur->value);
    free(cur);
    cur = next;
    ++i;
    CERASTES_CHECK(1 == 2);
  }
  CERASTES_UNFOLD(nodes(cur));
  if (t != NULL && t->left != NULL) {
    t->left->value = i;
    CERASTES_CHECK(1 == 2);
  }
  tn_free(t);
  dispose_ref(&out);
  return got;
}
int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  push(&a, 1);
  return w(a, 1);
}
