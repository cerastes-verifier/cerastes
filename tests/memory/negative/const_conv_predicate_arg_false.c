// expect: error postcondition @ L36
// mode: c23, c++20
// twin: tests/memory/const_conv_predicate_arg.c
// Pins: the precondition no longer says that the list is empty, so the getter through the dropping cast cannot show it
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe d02), before this file was first run
// Expect corrected after the first run: was L32, the `ensures` clause; a failed postcondition is reported at the exit, the clause is its note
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

void touch(const struct node *n)
    CERASTES_REQUIRES(nodes((struct node *)n))
    CERASTES_ENSURES(nodes((struct node *)n) && nodes_count((struct node *)n) == 0)
{
  (void)n;
}  // <- here
