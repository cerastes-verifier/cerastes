// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the twin proof of pred_seq_stack_reverse.c, line for line: `stack_reverse` of VeriFast's reverse.c over `nodes(n)`, `stack(s)`, the class-valued getters `node_values` and `stack_values` and the `pure` function `seq_reverse`): a class-valued getter (recursion over the nested instance), `cerastes_old_value(stack_values(s))` of a class-valued getter in an `ensures` and in a loop invariant (the C shape over the class type), two instances of one nullable predicate, a class equality over `seq_reverse` and `+`, the measure `node_values(n).size()`; `seq_reverse`'s tail is `s.subseq(1)`, the class's `cerastes_seq_drop(s, 1)` (no length bound is stated or needed)
// Pre-registered from record 0074 (Part X), before any run: verifies, as the C original (twins: negative/pred_seq_class_stack_reverse_not_reversed.cpp, and the C originals' twins in the class: negative/pred_seq_class_stack_reverse_swapped.cpp). UNSURE: (a) `cerastes_old_value` over a class-valued getter application, as a by-value argument of `seq_reverse` (a copy constructor over the old-value cast: P92b section 1.2); (b) `s.subseq(1)` in a `pure` body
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

CERASTES_PURE cerastes::seq<int> node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes::seq<int>() : cerastes::seq<int>(n->value) + node_values(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes::seq<int> stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}

CERASTES_PURE cerastes::seq<int> seq_reverse(cerastes::seq<int> s)
    CERASTES_DECREASES(s.size())
{
  return s.size() == 0 ? s : seq_reverse(s.subseq(1)) + cerastes::seq<int>(s[0]);
}

void stack_reverse(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && stack_values(s) == seq_reverse(cerastes_old_value(stack_values(s))))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  struct node *m = NULL;
  CERASTES_FOLD(nodes(m));
  CERASTES_INVARIANT(nodes(n) && nodes(m) && seq_reverse(cerastes_old_value(stack_values(s))) == seq_reverse(node_values(n)) + node_values(m))
  CERASTES_DECREASES(node_values(n).size())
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
