// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L48
// mode: c23, c++20
// twin: tests/memory/pred_loop_nodes_dispose.c
// Pins: 0070 item 12 and 'Not built' (home M8): a component of a `decreases` may be `g(a)` ALONE; `nodes_count(n) + 1` (a loop's and a function's) is refused, tag `unsupported_annotation` at the clause (today's refusal of an application in a `decreases`)
// Pre-registered from record 0070 item 12, before any run; two rejections: `unsupported_annotation` at each `decreases` line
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

void loop_plus(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n) + 1)  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

void fn_plus(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
    CERASTES_DECREASES(nodes_count(n) + 1)  // <- here
{
  (void)n;
}
