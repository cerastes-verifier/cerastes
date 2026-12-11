// expect: error conversion @ L34
// expect: error conversion @ L34
// expect: error overflow @ L34
// mode: c23, c++20
// twin: tests/memory/pred_seq_nodes_get_sum.c
// Pins: 0074 items 6 and 7 (S60 (b) `s60_b_seq_sum_len_row_fail.vpr`): `seq_sum`'s `ensures` uses the length in arithmetic with no `INT_MAX < len ||` guard: item 6's row `the length fits` is not provable for an arbitrary sequence (a bound the program does not state is a false alarm); one `conversion` error at the `ensures` line of the definition check (the body's own guard is untouched) | Pre-registered from record 0074 (Part B), before any run: one error: `conversion` at the `ensures` line of `seq_sum`. UNSURE: the category and whether the two uses of the length on that line (and the multiplication's overflow row) print as one error (rows of one atom with one text print once); the first run corrects the expectation by hand with the reason in this header (question 160) ; corrected after its first run (question 160, test-mutator report 3): the unguarded `ensures` line gives three errors for the one cause, all at L34: `conversion` ("in `cerastes_seq_len(...)`: the length of the sequence may not fit in `unsigned long`", item 6's row), `conversion` ("the value may not fit in `long long`") and `overflow` ("signed `long long` multiplication may overflow"); the first run listed two as unexpected because one conversion matched the original expect line (the multiplication of the bound by the length, no guard); two `expect:` lines added, the Pins line folded into this one and the blank line after the includes removed so no line number moves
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
    CERASTES_ENSURES(r, (long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s))  // <- here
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
