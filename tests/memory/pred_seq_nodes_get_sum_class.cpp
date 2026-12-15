// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the twin proof of pred_seq_nodes_get_sum.c, line for line: VeriFast's sum_full.c `nodes_get_sum`, recursive, over `nodes(n)` with the value clause `node_values(n->next).size() < INT_MAX`, the class-valued getter `node_values` and the total `pure` function `seq_sum`): the class's `size()` against an integer in a predicate's value clause (the `fold` row), `cerastes_old_value(node_values(n))` as an operand of `==` and the application `seq_sum(node_values(n))` in an `ensures`, the measure `node_values(n).size()`; `seq_sum`'s tail is `s.subseq(1)`, the class's `cerastes_seq_drop(s, 1)`
// Pre-registered from record 0074 (Part X), before any run: verifies, as the C original (twins: negative/pred_seq_class_nodes_get_sum_no_add.cpp, negative/pred_seq_class_seq_sum_no_guard.cpp). UNSURE: the rows of `s[0]` and `subseq(1)` hold under `s.size() != 0`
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
    result += n->value;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}
