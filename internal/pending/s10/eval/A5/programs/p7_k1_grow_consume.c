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

void grow(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n->next;
  m->value = 0;
  n->next = m;
}

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    grow(n);
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int main(void)
{
  struct node *h = node_new(NULL, 1);
  consume(h);
  return 0;
}
