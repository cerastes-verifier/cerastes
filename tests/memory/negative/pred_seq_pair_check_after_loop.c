// expect: error check @ L65
// mode: c23, c++20
// twin: tests/memory/pred_seq_pair_two_nulls.c
// Pins: 0074 item 10 (S60 (c) `s60_c_false_after_entry_fail.vpr`): `CERASTES_CHECK(0)` right after the two-empty-lists loop: the state after the loop (both instances inhaled again, the rows' assumptions) is reachable; one error, `check` at the check
// Pre-registered from record 0074 (Part B), before any run: one error: `check` at the `CERASTES_CHECK(0)` line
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

void spin_nulls(int k)
    CERASTES_REQUIRES(0 <= k)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  if (a != NULL || b != NULL) {
    abort();
  }
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
  CERASTES_CHECK(0);  // <- here
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(b));
}
