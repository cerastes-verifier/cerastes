// expect: rejected cerastes-predicate @ L18
// expect: rejected cerastes-predicate @ L23
// expect: rejected cerastes-predicate @ L28
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a predicate off the cycle whose body nests a refused predicate (`outer_nodes` nests `even_nodes`, which is on the cycle `even_nodes`/`odd_nodes`) is itself refused at its own definition: its nested `Q` is not a read predicate
// Pre-registered from record 0070 item 1, before any run; three rejections: `predicate` at `even_nodes`, `odd_nodes` (the cycle) and `outer_nodes` (off the cycle, nesting a refused predicate); each once, at its own definition (orchestrator's answer of 2026-12-06). UNSURE: whether `outer_nodes` draws its own line or only the cycle's two do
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

CERASTES_PREDICATE bool outer_nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && even_nodes(n->next));
}

void use(struct node *n)
    CERASTES_REQUIRES(outer_nodes(n))
{
  (void)n;
}
