// expect: rejected cerastes-unsupported_annotation @ L36
// mode: c23, c++20
// twin: tests/memory/pred_loop_nodes_dispose.c
// Pins: 0070 item 12 ("for a loop, over an instance of its invariant"): `nodes_count(m)` where the invariant holds `nodes(n)` only is refused, tag `unsupported_annotation` at the clause
// Pre-registered from record 0070 item 12, before any run; one rejection: `unsupported_annotation` at the `decreases` line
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

void spin_m(struct node *n, struct node *m, int k)
    CERASTES_REQUIRES(nodes(n) && nodes(m) && n != m && 0 <= k)
    CERASTES_ENSURES(nodes(n) && nodes(m))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(nodes_count(m))  // <- here
  while (i < k) {
    i++;
  }
}
