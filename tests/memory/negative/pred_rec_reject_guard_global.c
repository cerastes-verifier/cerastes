// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a guard on a global pointer, not on the parameter; audit A1 note 9: item 1 admits the guard only as `return p == NULL || (B);`: tag `predicate` at the predicate, once
// Pre-registered from record 0070 item 1, before any run (question-160 correction after the first run: the tool says `unsupported_expression` at the read of the global, decision 0041 item 12, which comes before the predicate's own refusal); one rejection: `predicate` at the predicate (the line of its declaration, as pred_reject_body_recursive.c); a guard on a global pointer, not on the parameter; audit A1 note 9: item 1 admits the guard only as `return p == NULL || (B);`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct node *g;

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return g == NULL || (cerastes_owns_block(n) && nodes(n->next));  // <- here
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
