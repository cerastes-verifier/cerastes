// expect: rejected cerastes-unsupported_statement @ L41
// mode: c23, c++20
// twin: tests/memory/pred_loop_nodes_dispose.c
// Pins: 0070 item 11 as amended by audit D (a predicate loop carries nothing but its holders; the cells of open scopes are never an instance's, but they are carried and a block's liveness would be counted twice): the function has a structure local `q` that the loop does NOT use, and the loop is otherwise the dispose loop of pred_loop_nodes_dispose.c; `unsupported_statement` at the loop keyword, home M8. The cell is left unused in the loop on purpose: the rule is about the function's cells, not their use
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

struct pair {
  int a;
  int b;
};

int free_with_cell(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  struct pair q = { 1, 2 };
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {  // <- here
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
  return q.a + q.b;
}
