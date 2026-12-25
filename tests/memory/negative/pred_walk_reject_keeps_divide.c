// expect: rejected cerastes-unsupported_annotation @ L38
// mode: c23, c++20
// twin: tests/memory/pred_walk_clause_param.c
// Pins: 0077 item 11 (question 1424): a division of a getter's value by a part without a getter that is no literal: `base + 1 != 0` would stand in the wand over a ghost alone
// Pre-registered from question 1424 and record 0077 item 11 (S14 session 2), before this file's first run: written after probes of the same shapes; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

int nodes_count_from(struct node *head, int base)
    CERASTES_REQUIRES(nodes(head) && 0 <= base && (long long)base + (long long)nodes_count(head) <= INT_MAX)
    CERASTES_ENSURES(r, nodes(head) && (long long)r == (long long)base + (long long)nodes_count(head))
{
  struct node *n = head;
  int i = base;
  CERASTES_INVARIANT(nodes(n) && 0 <= base && base <= i && i <= INT_MAX - nodes_count(n) && i - base + nodes_count(n) == cerastes_old_value(nodes_count(head)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i && base <= i && (nodes_count(n) / (base + 1LL) >= 0), cerastes_whole(nodes_count(n)) == i - base + nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
