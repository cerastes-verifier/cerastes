// expect: error postcondition @ L71
// mode: c23, c++20
// twin: tests/memory/pred_seq_stack_reverse.c
// Pins: 0074 items 8 and 9 (S60 (a) `s60_a_reverse_loop_no_invariant_fail.vpr`'s postcondition side): the `ensures` claims `stack_values(s) == cerastes_old_value(stack_values(s))` (the list unchanged) while the loop reverses it; one error, `postcondition` at the function's closing brace (the invariant itself holds)
// Pre-registered from record 0074 (Part B), before any run: one error: `postcondition` at the closing brace of `stack_reverse`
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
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

CERASTES_PURE cerastes_seq(int) seq_reverse(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? s : cerastes_seq_concat(seq_reverse(cerastes_seq_drop(s, 1)), cerastes_seq_of(int, cerastes_seq_at(s, 0)));
}

void stack_reverse(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  struct node *m = NULL;
  CERASTES_FOLD(nodes(m));
  CERASTES_INVARIANT(nodes(n) && nodes(m) && seq_reverse(cerastes_old_value(stack_values(s))) == cerastes_seq_concat(seq_reverse(node_values(n)), node_values(m)))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    n->next = m;
    m = n;
    n = next;
    CERASTES_FOLD(nodes(m));
  }
  CERASTES_UNFOLD(nodes(n));
  s->head = m;
  CERASTES_FOLD(stack(s));
}  // <- here
