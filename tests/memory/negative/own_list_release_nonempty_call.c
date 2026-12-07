// expect: error precondition @ L52
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 4: `main` pushes, then releases the stack as if it were empty: the call's pure clause `s->head == NULL` does not hold
// Pre-registered from record 0071 item 4, before any run; one error: `precondition` at the call of `stack_release_empty` (after the push, `s->head != NULL`)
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

void stack_release_empty(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
{
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 1);
  stack_release_empty(s);  // <- here
  return 0;
}
