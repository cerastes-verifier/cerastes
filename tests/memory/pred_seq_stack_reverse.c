// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3, 8, 9, 10 (the whole of VeriFast's tutorial_solutions/reverse.c `stack_reverse` over `nodes(n)`, `stack(s)`, the getters `node_values` and `stack_values` of type `cerastes_seq(int)` and the `pure` function `seq_reverse`): a sequence-valued getter (recursion over the nested instance, measure its instance), `cerastes_old_value(stack_values(s))` of a sequence-valued getter in a function's `ensures` and in a loop invariant, two instances of one nullable user predicate in one invariant (`nodes(n) && nodes(m)`: item 10's pair row and counted row, no fold inserted), a sequence equality over `seq_reverse` and `_concat` as the invariant's value conjunct, the measure `cerastes_seq_len(node_values(n))` (item 9), no lemma (S60 (a), (c))
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (`stack_reverse` of ports.md 1.1 with integer count getters replaced by sequence getters, as `internal/pending/m4.5f3/planning/spikes/syntax/cand_b.c` and S60 (a)/(c) `s60_c_reverse.vpr`; twins: negative/pred_seq_stack_reverse_swapped.c, pred_seq_stack_reverse_not_reversed.c). UNSURE: (a) whether the reader takes `cerastes_old_value(stack_values(s))` in an invariant that holds no `stack(s)` (the instance is unfolded in the loop; S60 (e) says yes); (b) the measure `cerastes_seq_len(node_values(n))` against the invariant's instance `nodes(n)`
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
    CERASTES_ENSURES(stack(s) && stack_values(s) == seq_reverse(cerastes_old_value(stack_values(s))))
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
}
