// expect: rejected cerastes-predicate @ L17
// expect: rejected cerastes-predicate @ L22
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): mutual recursion among predicates (the predicate graph has no cycle but a self-loop): each predicate on the cycle is refused at its own definition, tag `predicate`, once
// Pre-registered from record 0070 item 1, before any run; two rejections: `predicate` at `even_nodes` and at `odd_nodes` (each predicate of a cycle is refused at its own definition, once: the orchestrator's answer of 2026-12-06, record 0070 item 1 as filed)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool odd_nodes(struct node *n);

CERASTES_PREDICATE bool even_nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && odd_nodes(n->next));
}

CERASTES_PREDICATE bool odd_nodes(struct node *n)  // <- here
{
  return cerastes_owns_block(n) && even_nodes(n->next);
}

void use(struct node *n)
    CERASTES_REQUIRES(even_nodes(n))
{
  (void)n;
}
