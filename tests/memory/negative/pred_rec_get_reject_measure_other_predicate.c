// expect: rejected cerastes-unsupported_annotation @ L22
// expect: rejected cerastes-unsupported_annotation @ L30
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8 (question 551, audit B issue 2; home M8): a getter's `CERASTES_DECREASES` that names another predicate's instance (`nodes2(n)`: the measure is exactly the instance the body unfolds), and a second `CERASTES_DECREASES` on one getter
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; two rejections: `unsupported_annotation` at the measure of `count_a` and at the second measure of `count_b`. The first run decides the tag and the line of the second (it may be an EDG annotation diagnostic instead) (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes2(struct node *n);

CERASTES_PURE int count_a(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes2(n))  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + count_a(n->next));
}

CERASTES_PURE int count_b(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
    CERASTES_DECREASES(nodes(n))  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + count_b(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PREDICATE bool nodes2(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes2(n->next));
}
