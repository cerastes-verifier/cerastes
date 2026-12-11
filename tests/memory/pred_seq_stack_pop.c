// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3, 5, 8 (VeriFast's tutorial_solutions/sum_full.c `stack_pop` over `stack(s)`, the getters `node_values` and `stack_values`): a pop contract over an entry value, `cerastes_old_value(stack_values(s))` under `_drop` and `_at` in an `ensures` with their rows (`0 <= 1 <= len` and `0 <= 0 < len`, proved from the `requires` `0 < cerastes_seq_len(stack_values(s))` in the contract's well-formedness check and at the return), the predicate's value clause on an unfolded node (not folded again here: `free(head)` drops it), a sequence equality of a getter with an operation of its entry value
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (S60 (b) `s60_b_sum_full.vpr`'s `stack_pop`; twins: negative/pred_seq_stack_pop_drop_zero.c, pred_seq_stack_pop_at_one.c). UNSURE: whether the unfolded `stack(s)` and `nodes(head)` give `stack_values(s)` after the `fold` the value `drop(old, 1)`: Silicon's unfolding of the getter's definition needs the instance's body, which the `fold` provides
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

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes_seq(int) stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 0 < cerastes_seq_len(stack_values(s)))
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_seq_drop(cerastes_old_value(stack_values(s)), 1) && r == cerastes_seq_at(cerastes_old_value(stack_values(s)), 0))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  int result = head->value;
  s->head = head->next;
  free(head);
  CERASTES_FOLD(stack(s));
  return result;
}
