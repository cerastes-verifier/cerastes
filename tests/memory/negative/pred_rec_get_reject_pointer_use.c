// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L34
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8 (audit B issue 2; home M8): the pointer `n` used in a getter's value over a nullable predicate other than as `n == NULL`, `n != NULL` or a read of the object: `n ? 1 : 0` and `!n`
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; two rejections: `unsupported_annotation` at each `return` line (the tool: "a use of the pointer ... other than `p == NULL`, `p != NULL`, a read of the object and `g(p->m)`") (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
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

CERASTES_PURE int uses_bool(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n ? 1 : 0);  // <- here
}

CERASTES_PURE int uses_not(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), !n ? 0 : 1 + nodes_count(n->next));  // <- here
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
