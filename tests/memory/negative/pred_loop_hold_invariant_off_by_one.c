// expect: error invariant-preserved @ L76
// mode: c23, c++20
// twin: tests/memory/pred_loop_hold.c
// Pins: 0070 item 10 (the user's clauses of an invariant that holds an instance are checked as in any loop): `i < k` fails after the last iteration (`requires 0 < k` makes it hold on entry); one error, `invariant-preserved` at the invariant clause. It closes the mutation lane's survivors for the counter clause `0 <= i && i <= k` of a loop that holds an instance (the other twins of pred_loop_hold.c fail before that clause matters)
// Pre-registered from record 0070 item 10, before any run; one error: `invariant-preserved` at the invariant line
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

void spin(struct node *n, int k)
    CERASTES_REQUIRES(nodes(n) && 0 < k)
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i < k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}
