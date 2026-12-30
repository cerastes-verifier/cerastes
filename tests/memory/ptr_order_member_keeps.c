// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0088 item 1c: a loop's `keeps` clause can hold a pointer ordering, its condition with C's order and its kept statement one array; every accepted form found compares the walking pointer with itself or with null (il-analyst-P-3's probes, not a proof), where the two meanings agree, so this pair separates neither
// Pre-registered from il-analyst-P-3's report item 3 (its programs ran on p1 in C23; in C++20 only the good one, up to Silicon), before this file's first run: verifies
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
  int other;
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

int nodes_length(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS((n == NULL || (i == 0 ? n : n) >= n) && nodes_count(n) <= INT_MAX - i, (n == NULL || (i == 0 ? n : n) <= n) && cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
