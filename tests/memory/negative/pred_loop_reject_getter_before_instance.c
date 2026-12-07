// expect: rejected cerastes-unsupported_annotation @ L51
// mode: c23, c++20
// twin: tests/memory/pred_loop_popn.c
// Pins: 0070 item 10 (home M8): a getter application in an invariant is over an instance of the same invariant WRITTEN BEFORE it; `stack_count(s)` stands before `stack(s)`, so it keeps today's refusal, tag `unsupported_annotation` at the application
// Pre-registered from record 0070 item 10, before any run; one rejection: `unsupported_annotation` at the invariant line (today's tag and text for a getter in an invariant; the reader's refusal when no earlier conjunct holds the instance)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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

struct stack {
  struct node *head;
};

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

void f(struct stack *s, int n)
    CERASTES_REQUIRES(stack(s) && 0 <= n)
    CERASTES_ENSURES(stack(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= stack_count(s) && stack(s) && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}
