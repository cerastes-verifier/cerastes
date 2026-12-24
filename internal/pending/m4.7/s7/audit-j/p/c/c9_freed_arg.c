#include "j.h"
int f(int k)
    CERASTES_REQUIRES(0 <= k && k <= 5)
{
  struct on *n = mk3();
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  if (n != NULL && n->next != NULL) {
    n->next->value = k;
    struct on *m = n->next;
    free(m);
    push(&head, m->value);
    push(&head, n->value);
    CERASTES_CHECK(nodes_count(head) == 2 && n->next->value == k);
    n->next->value = nodes_count(head);
    CERASTES_CHECK(nodes_count(head) == n->next->value && m == n->next);
  }
  dispose_ref(&head);
  on_free(n);
  return 0;
}
int main(void)
{
  return f(1);
}
