// expect: error postcondition @ L71
// expect: native-ok
// mode: c++20
// twin: tests/memory/pred_seq_stack_reverse_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/pred_seq_stack_reverse_not_reversed.c, line for line): the `ensures` claims `stack_values(s) == cerastes_old_value(stack_values(s))` (the list unchanged) while the loop reverses it; one error, `postcondition` at the function's closing brace (the invariant itself holds); Pre-registered from record 0074 (Part X), before any run: one error: `postcondition` at the closing brace of `stack_reverse`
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
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)))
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
}  // <- here
