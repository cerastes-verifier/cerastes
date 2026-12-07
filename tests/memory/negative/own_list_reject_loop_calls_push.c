// expect: rejected cerastes-unsupported_statement @ L38
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8 and 0070 item 11 as amended by item 11 of the record (M8): a loop that calls `stack_push` counts as holding a fold, so it is a predicate loop; it uses the pointer variable `s`, which is not an instance's argument
// Pre-registered from record 0071 items 8 and 11, before any run; one rejection: `unsupported_statement` at the `while` line, in Part A as the `requires` refusal and after Part C as the `s` refusal (the same tag and line)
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

void push_n(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    stack_push(s, i);
    i++;
  }
}
