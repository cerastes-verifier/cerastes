// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a condition that is not the exact guard (`n != NULL &&` before the block atom of a recursive body): tag `predicate` at the predicate, once
// Pre-registered from record 0070 item 1, before any run; one rejection: `predicate` at the predicate (the line of its declaration, as pred_reject_body_recursive.c); a condition that is not the exact guard (`n != NULL &&` before the block atom of a recursive body)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return n != NULL && cerastes_owns_block(n) && nodes(n->next);
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
