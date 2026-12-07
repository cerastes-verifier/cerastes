// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/pred_two_chunks_disjunct.c
// Pins: 0071 item 13 and 0070's two-chunk limit (S58 (e)(i), audit D item 2): two instances of one predicate held (`a`, `b`) and the loop's invariant asks for `nodes(p)` of a pointer `p` the function knows nothing about: the held row at the loop's entry is the user's `permission` error, and under `--exhaleMode=2` the only report (greedy Silicon added an `internal` entry-check error behind it); on the paths where `p` aliases `a` or `b` the loop restores the instance, so no other error stands
// Pre-registered from record 0071 item 13 and S58 (e)(i), before any run; one error: `permission` at the invariant clause (the entry row, 0070 item 10), nothing else, no `internal`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void spin_unheld(struct node *a, struct node *b, struct node *p, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  int i = 0;
  CERASTES_INVARIANT(nodes(p) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}
