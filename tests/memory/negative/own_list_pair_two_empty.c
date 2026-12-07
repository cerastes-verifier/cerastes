// expect: error permission @ L54
// mode: c23, c++20
// twin: tests/memory/own_list_pair.c
// Pins: 0071 item 4 and the plan's section 1 (listed limits): two empty stacks passed to one call: two null list instances are feasible and sound, but the strict row `a->head != b->head` cannot tell them from one instance named twice (0070's false alarm); PINNED FALSE ALARM, a later row may accept it and re-expect this test (owner decision)
// Pre-registered from record 0071 item 4 and the plan's section 1, before any run; one error: `permission` at the call of `stack_push_both` (the pair row of the clause list's two list instances, after the sites' rows)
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

void stack_push_both(struct stack *a, struct stack *b, int value)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
{
  stack_push(a, value);
  stack_push(b, value);
}

int main(void)
{
  struct stack *a = create_stack();
  struct stack *b = create_stack();
  stack_push_both(a, b, 1);  // <- here
  return 0;
}
