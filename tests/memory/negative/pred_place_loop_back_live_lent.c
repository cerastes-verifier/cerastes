// expect: error permission @ L82
// mode: c23, c++20
// twin: tests/memory/pred_place_loop_pop.c
// Pins: the body lends the first node's liveness to a callee that keeps it: the liveness row at the back edge
// Written for record 0076 item 23 after Part B2's code, for the mutation lane (test-mutator-c)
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

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

void dispose_ref(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *first = *n;
  nodes_dispose(first);
  *n = NULL;
}

void note(struct node *p)
    CERASTES_REQUIRES(cerastes_live(p));

void f(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && *n != NULL)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && *n != NULL && 0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    struct node *first = *n;
    CERASTES_UNFOLD(nodes(first));
    note(first);
    CERASTES_FOLD(nodes(first));
    ++i;
  }  // <- here
}
