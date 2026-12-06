// expect: rejected cerastes-predicate @ L25
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 1 (audit B issue 2; home M8): a value clause that applies the getter to another link of the object (`n->prev`), not to the nested instance's argument `n->next`
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; one rejection: `predicate` at the predicate (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  struct node *prev;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->prev) < INT_MAX);
}
