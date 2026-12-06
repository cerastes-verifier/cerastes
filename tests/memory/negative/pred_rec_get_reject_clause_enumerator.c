// expect: rejected cerastes-predicate @ L26
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 1 (audit B issue 1; home M8): a value clause whose constant is an enumerator (`BOUND_FIVE`): refused in both modes at the predicate (C accepted it as an integer constant, C++ refused it later in the checker)
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; one rejection in each mode: `predicate` at the predicate, once the reader is fixed (audit B issue 1, edg-backend) (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

enum bound { BOUND_FIVE = 5 };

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

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < BOUND_FIVE);
}
