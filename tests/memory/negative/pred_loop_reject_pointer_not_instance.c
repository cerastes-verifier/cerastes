// expect: rejected cerastes-unsupported_statement @ L77
// mode: c23, c++20
// twin: tests/memory/pred_loop_hold.c
// Pins: 0070 item 11 (each pointer variable that 0047 item 10 would give a heap place is the argument of an instance of the invariant; any other: `unsupported_statement` at the loop, M8): `q` is used in the loop's condition and declared outside, and no instance of the invariant is over `q`
// Pre-registered from record 0070 item 11, before any run; one rejection: `unsupported_statement` at the `while` line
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
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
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

struct node *nodes_pop(struct node *n)
    CERASTES_REQUIRES(nodes(n) && 0 < nodes_count(n))
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) - 1)
{
  CERASTES_UNFOLD(nodes(n));
  struct node *next = n->next;
  free(n);
  return next;
}

void nodes_dispose_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) == 0)
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    abort();
  }
}

void spin_q(struct node *n, struct node *q, int k)
    CERASTES_REQUIRES(nodes(n) && nodes(q) && n != q && 0 <= k)
    CERASTES_ENSURES(nodes(n) && nodes(q))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k && q != NULL) {  // <- here
    i++;
  }
}
