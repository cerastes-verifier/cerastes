// audit B probe: an owner in memory stepped through an int ** alias (global, member of a local, member through a pointer)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

CERASTES_OWNING static int *g2 = NULL;

int x1_global_alias(void)
    CERASTES_REQUIRES(cerastes_owns(g2) && g2 == NULL)
    CERASTES_ENSURES(r, cerastes_owns(g2))
{
  g2 = (int *)malloc(sizeof(int));
  if (g2 == NULL) {
    return -1;
  }
  int **pp = &g2;
  (*pp)++;
  return 0;
}

int x2_member_local_alias(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  (*pp)++;
  (*pp)--;
  free(s.q);
  return 0;
}

void x3_member_ptr_alias(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  (*pp)++;
  (*pp)--;
}

int x4_member_local_alias_leak(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  int *keep = *pp;
  (*pp)++;
  free(keep);
  s.q = NULL;
  return 0;
}
