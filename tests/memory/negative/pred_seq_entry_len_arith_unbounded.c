// expect: error conversion @ L75
// expect: error overflow @ L75
// mode: c23, c++20
// twin: tests/memory/pred_seq_entry_ops.c
// Pins: 0074 item 6 (a length in arithmetic with no bound the program states): `2 * cerastes_seq_len(...)` in an `ensures` over an unbounded stack: the length may not fit in `unsigned long` (`conversion`) and the product may overflow (`overflow`), both at the `ensures` line; one cause, two errors; pinned as it behaves (first run of pred_seq_entry_ops.c); the fix is a stated bound such as `cerastes_seq_len(stack_values(s)) < 1000` in the `requires` or a guard in the expression
// Pre-registered from the first run of pred_seq_entry_ops.c (test-mutator report 7), before this file ran: `conversion` and `overflow` at the `ensures` line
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

void stack_nop(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 2 <= cerastes_seq_len(stack_values(s)))
    CERASTES_ENSURES(stack(s) && cerastes_seq_len(cerastes_seq_concat(cerastes_old_value(stack_values(s)), stack_values(s))) == 2 * cerastes_seq_len(stack_values(s)))  // <- here
{
  (void)s;
}
