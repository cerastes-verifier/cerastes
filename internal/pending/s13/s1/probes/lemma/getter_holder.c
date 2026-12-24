#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

CERASTES_PREDICATE bool stk(struct stack *s)
{
  return cerastes_owns(s->head) && s->head != NULL && cerastes_owns(s->head->value);
}

CERASTES_PURE int top(struct stack *s)
    CERASTES_REQUIRES(stk(s))
{
  return cerastes_unfolding(stk(s), s->head->value);
}
