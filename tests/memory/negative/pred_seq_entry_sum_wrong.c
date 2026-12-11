// expect: error postcondition @ L77
// mode: c23, c++20
// twin: tests/memory/pred_seq_entry_ops.c
// Pins: 0074 item 8 (an entry value as an argument of `seq_sum`): the function changes nothing and claims `seq_sum(now) == seq_sum(old) + 1`; the `+ 1` on a `long long` with the bound of `seq_sum` (it needs `INT_MAX < len ||` …) cannot overflow only if the sum is bounded: the claim fails as a `postcondition`, and the arithmetic's `overflow` row may too (UNSURE)
// Pre-registered from record 0074 (Part B), before any run: one error: `postcondition` at the closing brace (UNSURE: an `overflow` row at the `ensures` line, since `seq_sum(old) + 1` has no bound on `seq_sum`'s result for a long list; state `cerastes_seq_len(old) < 100` in the `requires` if the first run shows it)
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

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && node_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && cerastes_seq_len(node_values(rest)) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && node_values(r) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(node_values(rest))))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes_seq(int) stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

void stack_sum_wrong(struct stack *s)
    CERASTES_REQUIRES(stack(s) && cerastes_seq_len(stack_values(s)) < 100)
    CERASTES_ENSURES(stack(s) && seq_sum(stack_values(s)) == seq_sum(cerastes_old_value(stack_values(s))) + 1)
{
  (void)s;
}  // <- here
