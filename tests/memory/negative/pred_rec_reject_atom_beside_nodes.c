// expect: rejected cerastes-unsupported_annotation @ L22
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 4 (home M8): an atom beside an instance of a nullable predicate in one contract: `unsupported_annotation` at the clause
// Pre-registered from record 0070 item 4, before any run; one rejection: `unsupported_annotation` at the clause (as pred_reject_atom_beside_instance.c; the liveness line would be held twice)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void f(struct node *n)
    CERASTES_REQUIRES(nodes(n) && cerastes_owns_block(n))  // <- here
{
  (void)n;
}
