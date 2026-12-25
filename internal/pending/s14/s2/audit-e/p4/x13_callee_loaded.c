#include <cerastes.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_drop(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) {
    struct node *next = h->next;
    free(h);
    h = next;
  }
}

struct node *nodes_make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return NULL;
}

struct box {
  struct node *saved;
};

void same_or_abort(struct node *r, const struct box *b)
    CERASTES_REQUIRES(cerastes_reads(*b))
    CERASTES_ENSURES(cerastes_reads(*b) && r == b->saved)
{
  if (r != b->saved) {
    abort();
  }
}

void f(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  struct box s;
  s.saved = h;
  nodes_drop(h);
  struct node *r = nodes_make();
  if (r == NULL) {
    abort();
  }
  same_or_abort(r, &s);
}
