#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

static const int *kept;

typedef void keep_t(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));
void keepf(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
#ifndef __CERASTES__
{ kept = p; }
#else
;
#endif


int read_kept(void)
    CERASTES_REQUIRES(true)
#ifndef __CERASTES__
{ return kept != NULL ? *kept : 0; }
#else
;
#endif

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

int walk(struct node *n, keep_t *k)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int s = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    k(&n->value);
    n = n->next;
  }
  return s;
}

int main(void)
{
  struct node *h = node_new(NULL, 1);
  h = node_new(h, 2);
  h = node_new(h, 3);
  int r = walk(h, keepf);
  (void)r;
  nodes_dispose(h);
  return read_kept() != 0 ? 0 : 0;
}
