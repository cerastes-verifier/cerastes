// expect: error fold @ L47
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_capped.c
// Pins: 0070 items 1, 6 and 14: a value clause with a lower bound that the `requires` does not give (`1 <= nodes_count(n->next)`): the first clause of the body is its own `fold` row, and `nodes_cons` only knows `nodes_count(rest) < 2` (the getter's `ensures` gives `0 <= r`, not `1 <= r`); no `main`
// Pre-registered from record 0070 items 1, 8 and 14, before any run (a gap found by the mutation run of Part B, report 12); one error: `fold` at the `fold` (the clause `1 <= nodes_count(n->next)`; the clause `< 2` holds). Kills the mutants of the lower-bound clause row that the capped twins leave alive (its `0 <=` is implied by the getter's `ensures`)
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
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && 1 <= nodes_count(n->next) && nodes_count(n->next) < 2);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < 2)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));  // <- here
  return n;
}
