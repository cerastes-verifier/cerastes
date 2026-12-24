#include "j.h"
int k(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= n && nodes_count(head) == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct on *b = on_new(i, NULL);
    struct on *a = on_new(5, b);
    if (a == NULL) {
      abort();
    }
    if (a->next != NULL) {
      a->next->value = i;
    }
    push(&head, a->value);
    on_free(a);
    ++i;
    CERASTES_CHECK(1 == 2);
  }
  CERASTES_CHECK(1 == 2);
  dispose_ref(&head);
  return 0;
}
int main(void)
{
  return k(3);
}
