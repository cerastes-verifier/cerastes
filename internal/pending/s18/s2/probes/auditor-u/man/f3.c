#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int peek2(struct node *q)
    CERASTES_REQUIRES(cerastes_owns(q->next) && q->next != NULL && cerastes_owns(q->next->value))
    CERASTES_ENSURES(r, cerastes_owns(q->next) && q->next == cerastes_old(q->next) && cerastes_owns(q->next->value))
{
  return q->next->value;
}
int through(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  v = peek2(n);
  return v;
}
