// expect: error postcondition @ L53
// mode: c23, c++20
// twin: tests/memory/pred_seq_nodes_get_sum.c
// Pins: 0074 items 8 and 9 (S60 (b) `s60_b_nodes_sum_dropped_fail.vpr`): `result += n->value` is left out, so the `ensures` `r == seq_sum(node_values(n))` does not hold for a non-empty list; one error, `postcondition` at the `return` of `nodes_get_sum` (the recursion, the folds and the measure are fine)
// Pre-registered from record 0074 (Part B), before any run: one error: `postcondition` at the `return result;` line ; corrected after its first run (question 160, test-mutator report 3): the statement `(void)n->value;` is refused in C++20 as "a member access used as anything but a value" (unsupported_expression, the discard of a member access), a test mistake: the discard is now a read in an `if (n->value < 0) { abort(); }` on the same line (line numbers unchanged; a read into a local with `(void)` was tried first and the C++20 front end still warned #550-D "set but never used"); the expectation is unchanged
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
    if (n->value < 0) { abort(); }
  }
  CERASTES_FOLD(nodes(n));
  return result;  // <- here
}
