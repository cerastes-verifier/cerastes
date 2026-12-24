#include "j.h"
int f(struct on *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= n && n < 100)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  int got = 0;
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    got = o->next->next->value;
  }
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= n && nodes_count(head) == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    push(&head, i);
    ++i;
  }
  CERASTES_CHECK(nodes_count(head) == n);
  if (o != NULL && o->next != NULL) {
    struct on *m = o->next;
    push(&head, m->value);
    CERASTES_CHECK(nodes_count(head) == n + 1);
  }
  dispose_ref(&head);
  return got;
}
int main(void)
{
  struct on *c1 = on_new(1, NULL);
  struct on *c2 = on_new(2, c1);
  struct on *a = on_new(3, c2);
  int r = f(a, 4);
  on_free(a);
  return r == 1 ? 0 : 1;
}
