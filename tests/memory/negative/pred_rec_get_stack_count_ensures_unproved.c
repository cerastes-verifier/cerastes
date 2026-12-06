// expect: error postcondition @ L43
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_stack.c
// Pins: 0070 item 8 (F2): `stack_count`'s `ensures` states a bound that a longer stack breaks (no `main`)
// Pre-registered from record 0070 items 8 (F2), before any run; one error: `postcondition` at the getter's `return` (question-160 correction, first run: the file holds only the predicate and the getter; a Viper function whose `ensures` fails gets no definitional axiom, so every caller that needs its value failed too)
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
    CERASTES_ENSURES(r, 0 <= r && r <= 5)
{
  return cerastes_unfolding(stack(s), nodes_count(s->head));  // <- here
}
