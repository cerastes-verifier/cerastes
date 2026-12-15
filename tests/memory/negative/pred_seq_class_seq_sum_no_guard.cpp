// expect: error conversion @ L34
// expect: error conversion @ L34
// expect: error overflow @ L34
// expect: native-ok
// twin: tests/memory/pred_seq_nodes_get_sum_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/pred_seq_seq_sum_no_guard.c, line for line; `mode:` is left out, a `.cpp` file runs in C++20 by default, so that the header keeps the original's six lines): `seq_sum`'s `ensures` uses `s.size()` in arithmetic with no `INT_MAX < s.size() ||` guard, item 6's row `the length fits` is not provable for an arbitrary sequence; Pre-registered from record 0074 (Part X), before any run: the original's three errors at the `ensures` line (`conversion` for the length, `conversion` for the value in `long long`, `overflow` of the multiplication), the three the C original gives after its question-160 correction (the same atoms: `(long long)s.size()` is the same cast over the same length)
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
    CERASTES_ENSURES(r, (long long)INT_MIN * (long long)s.size() <= r && r <= (long long)INT_MAX * (long long)s.size())  // <- here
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
