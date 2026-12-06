// expect: rejected cerastes-unsupported_annotation @ L25
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8 (audit B issue 2; home M8: a getter's `requires` is exactly one instance; no consumer for a value condition in it): a getter application in a getter's `requires`
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; one rejection: `unsupported_annotation` at the `requires` line (as pred_get_reject_getter_applies_getter.c's second case) (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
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
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PURE int head_of_nonempty(struct node *n)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) > 0)  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
