// expect: rejected cerastes-predicate @ L23
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 1 (audit B issue 2; home M8): a value clause that applies a getter with a second (value) parameter (`nth(n->next, 3)`); a getter's parameter is one pointer
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; one rejection: `predicate` at the predicate (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nth(struct node *n, int k)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? k : n->value);
}

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nth(n->next, 3) < INT_MAX);
}
