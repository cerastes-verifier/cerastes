// expect: error null-dereference @ L52
// mode: c23, c++20
// twin: tests/memory/own_walk_callback.c
// Pins: 0076: the callback of a passed node is called without a null test (the walk keeps nothing about the values it has not read)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct node {
  CERASTES_OWNING struct node *next;
  fn_t *cb;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct node *node_new(void)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->cb = inc;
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

int nodes_apply(struct node *n, int x)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    x = n->cb(x);  // <- here
    n = n->next;
  }
  return x;
}

int main(void)
{
  struct node *h = node_new();
  int r = nodes_apply(h, 1);
  (void)r;
  nodes_dispose(h);
  return 0;
}
