#include <cerastes.h>
#include <stdlib.h>

struct stack;

struct node {
  CERASTES_OWNING struct node *next;
  struct stack *owner;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->owner = s;
  n->value = value;
  s->head = n;
}
