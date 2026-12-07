// expect: rejected cerastes-unsupported_statement @ L43
// mode: c23, c++20
// twin: tests/memory/pred_loop_nodes_dispose.c
// Pins: 0070 item 11 as amended by audit D (a predicate loop carries nothing but its holders; the audit's re-read probes p05 to p07 and R1's settle step): the function calls `tick`, which has a `static` local (reached through a callee: the loop carries a cell that a call may write); the loop is otherwise the dispose loop of pred_loop_nodes_dispose.c; `unsupported_statement` at the loop keyword, home M8. The thing is NOT used in the loop on purpose: the rule is about the function (or what it calls or declares), not about the use
// Pre-registered from record 0070 item 11, before any run; one rejection: `unsupported_statement` at the `while` line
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

int tick(void)
{
  static int t = 0;
  t = t + 1;
  return t;
}

int free_it(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  int t0 = tick();
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {  // <- here
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
  return t0;
}
