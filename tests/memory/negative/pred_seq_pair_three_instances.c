// expect: error permission @ L64
// mode: c23, c++20
// twin: tests/memory/pred_seq_pair_two_nulls.c
// Pins: 0074 item 10 (home M8; the strict rows stay for three or more instances of one predicate): three empty lists, `nodes(a) && nodes(b) && nodes(c)` all null: item 10's rows are for exactly two instances, so the strict pair row `a != b` fails at the entry and the path ends there; PINNED FALSE ALARM, one error, `permission` at the invariant clause; a later row (M8) may accept it and re-expect this test (owner decision)
// Pre-registered from record 0074 (Part B), before any run: one error: `permission` at the invariant line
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
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

void spin_three(int k)
    CERASTES_REQUIRES(0 <= k)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  if (a != NULL || b != NULL) {
    abort();
  }
  struct node *c = nodes_nil();
  if (c != NULL) {
    abort();
  }
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && nodes(c) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(b));
  CERASTES_UNFOLD(nodes(c));
}
