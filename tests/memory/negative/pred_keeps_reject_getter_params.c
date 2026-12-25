// expect: rejected cerastes-unsupported_annotation @ L63
// mode: c23, c++20
// twin: tests/memory/pred_loop_dispose.c
// Pins: R7: a getter of the walked predicate with a second parameter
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

CERASTES_PURE int nodes_count_plus(struct node *n, int k)
    CERASTES_REQUIRES(nodes(n) && 0 <= k && k <= 1)
    CERASTES_ENSURES(r, 0 <= r)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : k);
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
  CERASTES_KEEPS(nodes_count_plus(n, 1) <= INT_MAX, true)  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  CERASTES_FOLD(stack(s));
  return i;
}
