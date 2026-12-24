// expect: error permission @ L85
// mode: c23, c++20
// twin: tests/memory/pred_addr_getter_check.c
// Pins: record 0076 item 23 (question 830): a getter over `head` in a `check` after a callee kept the cell, so that the function does not hold `head` itself
// From Audit B1's probe ca08 (auditor-report-1.md), written after Part B1's code (test-mutator-b); not pre-registered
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

struct node *create(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && nodes_count(r) == 0)
{
  struct node *z = NULL;
  CERASTES_FOLD(nodes(z));
  return z;
}

void take(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
{
  struct node *first = *n;
  nodes_dispose(first);
}

void kept(void)
{
  struct node *head = create();
  take(&head);
  CERASTES_CHECK(nodes_count(head) == 0);
}
