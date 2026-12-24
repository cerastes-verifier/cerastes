// expect: error permission @ L79
// mode: c23, c++20
// twin: tests/memory/pred_addr_loop_filter.c
// Pins: record 0076 item 23: at the end of an iteration the plain holder is an alias of the value in the local, both null, so one instance of the null pointer is held and the invariant claims two: the counted row at the back edge (its second conjunct)
// Written after Part B1's code for a row that the mutation lane found unexercised (test-mutator-b); not pre-registered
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

void alias(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  struct node *cur = NULL;
  CERASTES_FOLD(nodes(cur));
  int i = 0;
  CERASTES_INVARIANT(nodes(cur) && nodes(head) && 0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    nodes_dispose(cur);
    cur = head;
    ++i;
  }
  nodes_dispose(cur);
  dispose_ref(&head);
}
