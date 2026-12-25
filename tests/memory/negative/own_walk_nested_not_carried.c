// expect: error leak @ L49
// mode: c23, c++20
// twin: tests/memory/own_walk_nested_alloc.c
// Pins: 0077 item 6, the K1 row at the innermost enclosing back edge: a list made in the outer body, walked, and not carried or disposed
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *node_new(int value)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = value;
  return n;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void nodes_churn(int k)
    CERASTES_REQUIRES(0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *h = node_new(i);
    struct node *n = h;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      n = n->next;
    }  // <- here
    i++;
  }
}
