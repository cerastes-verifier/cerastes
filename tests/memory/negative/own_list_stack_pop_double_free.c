// expect: error invalid-free @ L50
// mode: c23, c++20
// twin: tests/memory/own_list_stack_pop.c
// Pins: 0071 item 6: a second `free(head)`: after the first the cell test and the instance test of the inserted `unfold`'s guard are both false, so nothing is opened and the free finds no block: one `invalid-free` at the second `free`
// Pre-registered from record 0071 item 6, before any run; one error: `invalid-free` at the second `free(head)` (the guard cannot resurrect a freed node)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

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

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *head = s->head;
  int result = head->value;
  s->head = head->next;
  free(head);
  free(head);  // <- here
  return result;
}

void stack_push_pop(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  stack_push(s, value);
  stack_pop(s);
}
