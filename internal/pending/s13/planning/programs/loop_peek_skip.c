#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
int count_neg(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, 0 <= r)
{
  int c = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= c && c <= 1)
  while (n != NULL) {
    if (n->next != NULL && n->next->value < 0) { c = 1; }
    struct node *next = n->next;
    free(n);
    n = NULL;
  }
  return c;
}
