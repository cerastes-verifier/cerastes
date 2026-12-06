// expect: rejected cerastes-predicate @ L25
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 1 (home M8): a value clause that applies the getter to the parameter itself, not to the nested argument (M8: an application on anything but the nested argument): tag `predicate` at the predicate, once
// Pre-registered from record 0070 item 1, before any run; one rejection: `predicate` at the predicate's definition line (UNSURE: the prototype's line is the other candidate); a body that is not exactly the positive-identification form is refused as a whole (as pred_rec_reject_body_static_assert.c); a value clause that applies the getter to the parameter itself, not to the nested argument (M8: an application on anything but the nested argument)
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

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n) < INT_MAX);
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
