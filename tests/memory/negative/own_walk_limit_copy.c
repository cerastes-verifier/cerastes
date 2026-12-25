// expect: error leak @ L43
// mode: c23, c++20
// twin: tests/memory/own_walk_nested_alloc.c
// Pins: 0077 'Not built' (M8): a walk that holds a second instance in its invariant (a copy loop) is no kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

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

struct node *nodes_copy_reversed(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)))
{
  struct node *m = NULL;
  int k = 100;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && (m == NULL || cerastes_owns_block(m)) && 0 <= k)
  CERASTES_DECREASES(k)
  while (n != NULL && k > 0) {
    struct node *c = (struct node *)malloc(sizeof(struct node));
    if (c == NULL) {
      abort();
    }
    c->value = n->value;
    c->next = m;
    m = c;
    n = n->next;
    k--;
  }  // <- here
  nodes_dispose(n);
  return m;
}
