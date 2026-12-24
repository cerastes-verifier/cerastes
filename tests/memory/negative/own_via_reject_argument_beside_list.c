// expect: rejected cerastes-unsupported_expression @ L35
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: 0073 'Not built' (0076 item 20): a chain read in an argument beside a list (`stack_push(s, s->head->value)`)
// Pre-registered from record 0073, Not built (S13), before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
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
  n->value = value;
  s->head = n;
}

void stack_dup(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  stack_push(s, s->head->value);  // <- here
}
