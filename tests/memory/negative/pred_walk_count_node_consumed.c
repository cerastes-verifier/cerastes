// expect: error leak @ L69
// expect: error leak @ L69
// mode: c23, c++20
// twin: tests/memory/pred_walk_count.c
// Pins: 0077 items 5 and 12: the body gives a member of the passed node away: the script's `fold` misses it (`insufficient permission`)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction; first-run correction (question 160): two rows at the loop's closing brace, the ordinary leak row beside the script `fold`'s, not one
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

void consume(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}

int stack_get_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == stack_count(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(stack_count(s)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    consume(&n->value);
    n = n->next;
    i++;
  }  // <- here
  CERASTES_FOLD(stack(s));
  return i;
}
