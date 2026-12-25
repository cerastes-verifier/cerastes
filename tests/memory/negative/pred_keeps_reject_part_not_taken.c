// expect: rejected cerastes-unsupported_annotation @ L59
// mode: c23, c++20
// twin: tests/memory/pred_loop_dispose.c
// Pins: a part of the condition that the clause does not take (a comparison with the address of an element)
// Written from Audit CB of S14 (should-fix 2) and record 0077 item 11 before its first run; one rejection
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE int stack_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
{
  return cerastes_unfolding(stack(s), nodes_count(s->head));
}

int stack_get_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == stack_count(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  struct node *n = head;
  int i = 0;
  int b[2] = {0, 0};
  int *q = b;
  b[0] = *q;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(stack_count(s)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(&b[1] == q, true)  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  CERASTES_FOLD(stack(s));
  return i;
}
