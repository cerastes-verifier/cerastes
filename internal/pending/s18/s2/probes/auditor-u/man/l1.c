#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};

int peek(struct node *q)
    CERASTES_REQUIRES(cerastes_owns(q->value))
    CERASTES_ENSURES(r, cerastes_owns(q->value) && r == q->value)
{
  return q->value;
}
/* 1: a holder's chain read under a condition, then in a loop whose invariant names the cell */
int holder_loop_atom(struct stack *s, int have, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head == NULL) {
    return 0;
  }
  int v = have && s->head->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s->head->value > 3) {
      v = 1;
    }
    i = i + 1;
  }
  return v;
}
/* 2: the same, the loop's condition reads it */
int holder_loop_cond(struct stack *s, int have, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head == NULL) {
    return 0;
  }
  int v = have && s->head->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k && s->head->value > i) {
    i = i + 1;
  }
  return v;
}
/* 3: a switch in a loop over a node chain the invariant does not name */
int switch_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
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
      v = 0;
      break;
    }
    i = i + 1;
  }
  return v;
}
