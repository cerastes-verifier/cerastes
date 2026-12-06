// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L35
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8 (question 551; home M8): a measure on a getter that is not `CERASTES_DECREASES(P(p))` over the instance its body unfolds: a constant, another getter's application (a getter cannot name itself in its own contract: unwritable), and `P(p)` on a getter that does not apply itself
// Pre-registered from record 0070 item 8, before any run; three rejections: `unsupported_annotation` at each `CERASTES_DECREASES` line (a measure on any other getter is refused)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int count_zero(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(0)  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + count_zero(n->next));
}

CERASTES_PURE int count_other(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(count_zero(n))  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + count_other(n->next));
}

CERASTES_PURE int head_measure(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
