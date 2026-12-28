#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int node_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  struct node *q = (struct node *)malloc(sizeof(struct node));
  if (q == NULL) {
    abort();
  }
  q->next = NULL;
  q->value = 7;
  CERASTES_FOLD(cerastes_owns_block(q));
  CERASTES_UNFOLD(cerastes_owns_block(q));
  free(q);
  int v = have && n->next->value > 0;
  int i = 0;
  if (have) {
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_INVARIANT(cerastes_reads(n->next) && n->next != NULL && cerastes_reads(n->next->value))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i = i + 1;
  }
  }
  return v;
}
