#include "hdr.h"
#include "disp.h"
void g(int k)
    CERASTES_REQUIRES(0 <= k && k <= 100)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 0;
  s->head = m;
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  (void)total;
  free(m);
  free(s);
}
