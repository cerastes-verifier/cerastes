// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a second block atom in a body (`cerastes_owns_block(p) && cerastes_owns_block(p->next)`): tag `predicate` at the predicate, once
// Pre-registered from audit A1 (probe reader1.c c26), before the fixes land; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool two_atoms(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && cerastes_owns_block(n->next));
}

void use_two_atoms(struct node *n)
    CERASTES_REQUIRES(two_atoms(n))
{
  (void)n;
}
