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

void work(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    if (c->value == k) {
      break;
    }
    struct node *next = c->next;
    if (next == NULL) {
      break;
    }
    c = next;
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->value = 9;
  m->next = c->next;
  c->next = m;
}

int main(void)
{
  struct node *h = node_new(NULL, 1);
  h = node_new(h, 2);
  h = node_new(h, 3);
  work(h, 2);
  nodes_dispose(h);
  return 0;
}
