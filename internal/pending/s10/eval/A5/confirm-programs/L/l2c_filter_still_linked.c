#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *node_new(struct node *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = v;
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

struct node *work(struct node *n, int k)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  (void)k;
  struct node *out = NULL;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && (out == NULL || cerastes_owns_block(out)))
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    if (n->value == k) {
      n->next = out;
      out = n;
      next = n;
    } else {
      free(n);
    }
    n = next;
  }
  return out;
}

int main(void)
{
  struct node *h = node_new(NULL, 1);
  h = node_new(h, 2);
  h = node_new(h, 3);
  h = work(h, 2);
  nodes_dispose(h);
  return 0;
}
