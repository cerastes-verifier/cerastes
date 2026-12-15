// expect: error postcondition @ L53
// expect: native-ok
// mode: c++20
// twin: tests/memory/pred_seq_nodes_get_sum_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/pred_seq_nodes_get_sum_no_add.c, line for line): `result += n->value` is left out (the read stays in an `if`), so the `ensures` `r == seq_sum(node_values(n))` does not hold for a non-empty list; one error, `postcondition` at the `return` of `nodes_get_sum`; Pre-registered from record 0074 (Part X), before any run: one error: `postcondition` at the `return result;` line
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && node_values(n->next).size() < INT_MAX);
}

CERASTES_PURE long long seq_sum(cerastes::seq<int> s)
    CERASTES_ENSURES(r, INT_MAX < s.size() || ((long long)INT_MIN * (long long)s.size() <= r && r <= (long long)INT_MAX * (long long)s.size()))
    CERASTES_DECREASES(s.size())
{
  return (s.size() == 0 || INT_MAX < s.size()) ? 0 : s[0] + seq_sum(s.subseq(1));
}

long long nodes_get_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && node_values(n) == cerastes_old_value(node_values(n)) && r == seq_sum(node_values(n)))
    CERASTES_DECREASES(node_values(n).size())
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
