// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_capped.c
// Pins: 0070 item 8: the getter's `ensures` states `r <= 1` where the clauses allow 2 (no `main`)
// Pre-registered from record 0070 item 8, before any run; one error: `postcondition` at the getter's `return` (question-160 correction, first run: the file holds only the predicate and the getter; a Viper function whose `ensures` fails gets no definitional axiom, so every caller that needs its value failed too)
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
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));  // <- here
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && 0 <= nodes_count(n->next) && nodes_count(n->next) < 2);
}
