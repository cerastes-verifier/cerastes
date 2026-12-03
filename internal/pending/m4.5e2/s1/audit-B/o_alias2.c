// audit B probe: an owning member stepped through an int ** alias, then handed back or handed on
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void buf_destroy(struct buf *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    free(p->q);
    free(p);
  }
}

void x5_return_interior(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  (*pp)++;
}

void x5b_return_interior_preexisting(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  *pp = &(*pp)[1];
}

int x8_call_destroy(void)
{
  struct buf *b = (struct buf *)malloc(sizeof(struct buf));
  if (b == NULL) {
    return -1;
  }
  b->n = 0;
  b->q = (int *)malloc(sizeof(int));
  if (b->q == NULL) {
    free(b);
    return -1;
  }
  int **pp = &b->q;
  (*pp)++;
  buf_destroy(b);
  return 0;
}

int x8b_call_destroy_preexisting(void)
{
  struct buf *b = (struct buf *)malloc(sizeof(struct buf));
  if (b == NULL) {
    return -1;
  }
  b->n = 0;
  b->q = (int *)malloc(sizeof(int));
  if (b->q == NULL) {
    free(b);
    return -1;
  }
  int **pp = &b->q;
  *pp = &(*pp)[1];
  buf_destroy(b);
  return 0;
}

int x9_free_interior_member(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  (*pp)++;
  free(s.q);
  return 0;
}

int x10_leak_member(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  (*pp)++;
  return 0;
}
