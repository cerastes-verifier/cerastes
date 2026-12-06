// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8: the recursive getter without its `n == NULL ?` guard: `n->next` is read (and the getter applied to it) where `n` may be null (no `main`)
// Pre-registered from record 0070 item 8, before any run; one error: `null-dereference` at the getter's `return` (the `pg_...__wf` row for a nested application where `p` may be null: "reads `n->next` under `nodes(n)`, which holds no object when `n` is null") (question-160 correction, first run: the file holds only the predicate and the getter; a Viper function whose `ensures` fails gets no definitional axiom, so every caller that needs its value failed too)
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
  return cerastes_unfolding(nodes(n), 1 + nodes_count(n->next));  // <- here
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}
