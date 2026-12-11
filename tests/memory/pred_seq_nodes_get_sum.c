// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3, 4, 6, 8, 9 (VeriFast's tutorial_solutions/sum_full.c `nodes_get_sum`, recursive, over `nodes(n)` with the value clause `cerastes_seq_len(node_values(n->next)) < INT_MAX`, the getter `node_values` and the total `pure` function `seq_sum` whose length guard is inside its body and which has no `requires`, S60 (b)): the sequence length against an integer in a predicate's value clause (the `fold` row), a recursive getter application inside `seq_sum`, `cerastes_old_value(node_values(n))` as an operand of `==` and the application `seq_sum(node_values(n))` in an `ensures` (fact (i): the element range of a getter's value), the length measure of a function `cerastes_seq_len(node_values(n))` (a recursion over an instance), the guarded `long long` bounds of `seq_sum` (the length enters arithmetic: item 6's conversion row, guarded by `INT_MAX < len`)
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (S60 (b) `s60_b_sum_full.vpr`'s `nodes_get_sum` and `seq_sum` in emitted form; twins: negative/pred_seq_nodes_get_sum_no_add.c, pred_seq_seq_sum_no_guard.c). UNSURE: (a) the spelling of the length in arithmetic (`(long long)cerastes_seq_len(s)`): whether a cast to `long long` gets a conversion row of its own that the guard `INT_MAX < len` discharges; (b) the `fold`'s value-clause row `cerastes_seq_len(node_values(next)) < INT_MAX` is proved from the recursive call's ensures and the unfolded clause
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

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

long long nodes_get_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && node_values(n) == cerastes_old_value(node_values(n)) && r == seq_sum(node_values(n)))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  long long result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    result = nodes_get_sum(next);
    result += n->value;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}
