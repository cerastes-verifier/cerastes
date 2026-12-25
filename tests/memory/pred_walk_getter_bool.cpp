// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0077 item 11: a clause over a getter that returns a `bool` (C++ only: in C the getter's `?:` gives `int`, a limit older than S14)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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

CERASTES_PURE bool nodes_has_zero(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? false : (n->value == 0 ? true : nodes_has_zero(n->next)));
}

bool nodes_scan_zero(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && r == nodes_has_zero(head))
{
  struct node *n = head;
  bool found = false;
  CERASTES_INVARIANT(nodes(n) && (found || nodes_has_zero(n)) == cerastes_old_value(nodes_has_zero(head)))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS(true, cerastes_whole(nodes_has_zero(n)) == (found || nodes_has_zero(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    if (n->value == 0) {
      found = true;
    }
    n = n->next;
  }
  return found;
}
