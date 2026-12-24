#include "j.h"
int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= n && nodes_count(head) == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct on *b = mk3();
    int c = 0;
    CERASTES_INVARIANT((b == NULL || cerastes_owns_block(b)) && 0 <= c && c <= 1)
    while (b != NULL) {
      if (b->next != NULL && b->next->value == i) {
        c = 1;
        CERASTES_CHECK(1 == 2);
      }
      struct on *next = b->next;
      free(b);
      b = next;
    }
    CERASTES_CHECK(1 == 2);
    push(&head, c);
    ++i;
    CERASTES_CHECK(1 == 2);
  }
  CERASTES_CHECK(1 == 2);
  dispose_ref(&head);
  return 0;
}
int main(void)
{
  return f(3);
}
