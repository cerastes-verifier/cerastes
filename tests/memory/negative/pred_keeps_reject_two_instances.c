// expect: rejected cerastes-unsupported_annotation @ L53
// mode: c23, c++20
// twin: tests/memory/pred_loop_dispose.c
// Pins: R3: the clause on a loop whose invariants hold two instances
// Pre-registered from record 0077 item 11 and the reader's forms (edg-backend-b/keeps-forms.md, S14 Commit 2b), before any run; one rejection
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

void both(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  CERASTES_KEEPS()  // <- here
  while (i < 1) {
    i++;
  }
}
