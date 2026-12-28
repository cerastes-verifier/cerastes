#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack { CERASTES_OWNING struct node *head; int size; };
int holder_loop(struct stack *s, int have, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(h));
  CERASTES_FOLD(cerastes_owns_block(h));
  int v = have && s->head->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    v = s->head->value;
    i = i + 1;
  }
  return v;
}
int switch_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    switch (n->next->value) {
    case 1:
      v = 1;
      break;
    default:
      v = 2;
    }
    i = i + 1;
  }
  return v;
}
