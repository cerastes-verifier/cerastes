#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};
int holder_loop(struct stack *s, int have, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head == NULL) {
    return 0;
  }
  int v = have && s->head->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_INVARIANT(cerastes_reads(s->head) && s->head != NULL && cerastes_reads(s->head->value))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s->head->value > 3) {
      v = 1;
    }
    i = i + 1;
  }
  return v;
}
