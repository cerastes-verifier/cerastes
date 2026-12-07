// expect: rejected cerastes-unsupported_annotation @ L77
// mode: c23, c++20
// twin: tests/memory/pred_loop_old_value.c
// Pins: 0070 item 9: each argument of `cerastes_old_value` in an invariant is a parameter the function never assigns; `n` is assigned (`n = t`), so the reader refuses it, tag `unsupported_annotation` at the clause (the value `old(pg(n))` would name another list than the loop's `n`)
// Pre-registered from record 0070 item 9, before any run; one rejection: `unsupported_annotation` at the invariant line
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

void spin_assigned(struct node *n, int k)
    CERASTES_REQUIRES(nodes(n) && 0 <= k)
    CERASTES_ENSURES(nodes(n))
{
  struct node *t = n;
  n = t;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= cerastes_old_value(nodes_count(n)))  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}
