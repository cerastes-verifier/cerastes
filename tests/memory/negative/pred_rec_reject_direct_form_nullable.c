// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 8 (home M8): the direct form `cerastes_unfolding(P(a), e)` over a nullable predicate (it would read `n->value` where `n` may be null): refused at the clause
// Pre-registered from record 0070 item 8 (the direct form), before any run; one rejection: `unsupported_annotation` at the clause. UNSURE of the tag (as pred_get_reject_direct_form_foreign_instance.c: the encoder's own); Part B's item 8 text says `refused over a nullable predicate`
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
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && cerastes_unfolding(nodes(n), n->value) == 0)  // <- here
{
}
