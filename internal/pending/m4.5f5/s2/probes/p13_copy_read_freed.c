#include "hdr.h"
#include "disp.h"
void f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
{
  struct node *n = s->head;
  s->head = NULL;
  nodes_dispose(n);
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n == NULL) {
      total++;
    }
    i++;
  }
  (void)total;
  free(s);
}
