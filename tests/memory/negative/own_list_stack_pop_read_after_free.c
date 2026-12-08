// expect: error permission @ L49
// mode: c23, c++20
// twin: tests/memory/own_list_stack_pop.c
// Pins: 0071 item 6: the result is read after the node is freed (`return head->value;`): the inserted `unfold`'s guard is false (no cell, no instance), so the read is the ordinary `permission` error: the guard cannot skip an unfold and then verify
// Pre-registered from record 0071 item 6, before any run; one error: `permission` at the read (as heap_use_after_free.c: any access after `free` is `permission`)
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
  s->head = head->next;
  free(head);
  return head->value;  // <- here
}

void stack_push_pop(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  stack_push(s, value);
  stack_pop(s);
}
