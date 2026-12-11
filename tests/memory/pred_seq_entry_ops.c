// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3, 5, 8 (an entry value under every operation): an identity function whose `ensures` applies `cerastes_old_value(stack_values(s))` under `_at`, `_take`, `_drop`, `_concat` and `_len` (the rows `1 < len`, `0 <= 1 <= len` proved from the `requires` in the contract's well-formedness check) and as an argument of `seq_sum`; the `==` between the entry value and the getter after a body that does nothing
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (twins: negative/pred_seq_entry_take_unguarded.c, _at_unguarded.c, _drop_unguarded.c, _sum_wrong.c). UNSURE: the `2 * cerastes_seq_len(...)` conjunct (the length in arithmetic: item 6's row `fits size_t` for the product, which a reader may refuse as an unbounded length): drop it from the file if the first run says so and say why in the header ; corrected after its first run (question 160, test-mutator report 7): the UNSURE conjunct `2 * cerastes_seq_len(...)` was refused as predicted, with two errors at its line, `conversion` ("in `cerastes_seq_len(stack_values(s))`: the length of the sequence may not fit in `unsigned long`") and `overflow` ("unsigned `unsigned long` multiplication may overflow"): a length in arithmetic needs a bound the program states (item 6); the conjunct is dropped from this file (the length in arithmetic stays covered by seq_sum's guarded rows and by the pin pred_seq_entry_len_arith_unbounded.c)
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
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)) && cerastes_seq_at(cerastes_old_value(stack_values(s)), 1) == cerastes_seq_at(stack_values(s), 1) && cerastes_seq_take(cerastes_old_value(stack_values(s)), 1) == cerastes_seq_take(stack_values(s), 1) && cerastes_seq_drop(cerastes_old_value(stack_values(s)), 1) == cerastes_seq_drop(stack_values(s), 1) && seq_sum(stack_values(s)) == seq_sum(cerastes_old_value(stack_values(s))))
{
  (void)s;
}
