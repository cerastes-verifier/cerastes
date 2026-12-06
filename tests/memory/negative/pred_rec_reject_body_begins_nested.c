// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a body that begins with the nested instance instead of the block atom (`begins(p->next) && cerastes_owns_block(p)`): tag `predicate` at the predicate, once
// Pre-registered from audit A1 (probe reader1.c c6), before the fixes land; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool begins(struct node *n)  // <- here
{
  return n == NULL || (begins(n->next) && cerastes_owns_block(n));
}

void use_begins(struct node *n)
    CERASTES_REQUIRES(begins(n))
{
  (void)n;
}
