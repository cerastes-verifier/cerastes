// expect: error fold @ L72
// mode: c23, c++20
// twin: tests/memory/pred_walk_push_all.c
// Pins: 0077 item 7 (K2's condition row): a first condition that holds for every node the walk passed and not for the list it is given back with, after the write into the last node
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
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

void stack_push_all(struct stack *s, struct stack *other)
    CERASTES_REQUIRES(stack(s) && stack(other) && (long long)stack_count(s) + (long long)stack_count(other) <= INT_MAX)
    CERASTES_ENSURES(stack(s) && (long long)stack_count(s) == (long long)cerastes_old_value(stack_count(other)) + (long long)cerastes_old_value(stack_count(s)))
{
  CERASTES_UNFOLD(stack(s));
  CERASTES_UNFOLD(stack(other));
  struct node *head0 = other->head;
  free(other);
  struct node *n = head0;
  if (n != NULL) {
    int k = 0;
    CERASTES_INVARIANT(nodes(n) && n != NULL && 0 <= k && k <= INT_MAX - nodes_count(n) && k + nodes_count(n) == cerastes_old_value(stack_count(other)))
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= 1000 - k, cerastes_whole(nodes_count(n)) == k + nodes_count(n))
    for (;;) {
      CERASTES_UNFOLD(nodes(n));
      struct node *next = n->next;
      if (next == NULL) {
        CERASTES_UNFOLD(nodes(next));
        break;
      }
      n = next;
      k++;
    }
    (void)k;
    n->next = s->head;
    CERASTES_FOLD(nodes(n));  // <- here
    s->head = head0;
  } else {
    CERASTES_UNFOLD(nodes(n));
  }
  CERASTES_FOLD(stack(s));
}
