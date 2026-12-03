// audit B probe: owners stepped; every function should report an error at or after the step
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

struct outer {
  int k;
  struct buf b;
};

CERASTES_OWNING static int *g = NULL;

int o1_step_back_free(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p++;
  p--;
  free(p);
  return 0;
}

int o2_value_then_free_old(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *w = p++;
  free(w);
  return 0;
}

int o3_alias_step(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int **pp = &p;
  (*pp)++;
  (*pp)--;
  free(p);
  return 0;
}

int o4_alias_value(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int **pp = &p;
  int *w = (*pp)++;
  free(w);
  return 0;
}

int o5_taken_by_name(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int **pp = &p;
  (void)pp;
  p += 1;
  p -= 1;
  free(p);
  return 0;
}

int o6_member_local(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int *w = s.q++;
  free(w);
  return 0;
}

void o7_member_ptr_value(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *w = p->q++;
  free(w);
  p->q = NULL;
}

void o8_member_ptr_back(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q += 1;
  p->q -= 1;
}

void o9_nested_member(struct outer *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->b.q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->b.q++;
  p->b.q--;
}

int o10_global(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g == NULL)
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return -1;
  }
  int *w = g++;
  free(w);
  g = NULL;
  return 0;
}

int o11_static_local(void)
{
  CERASTES_OWNING static int *s = NULL;
  if (s == NULL) {
    s = (int *)malloc(sizeof(int));
  }
  if (s != NULL) {
    s++;
    s--;
  }
  return 0;
}

void o12_ptrptr_member(struct buf **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp) && (*pp)->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp))
{
  (*pp)->q++;
  (*pp)->q--;
}

int o13_add_zero_ok(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p += 0;
  free(p);
  return 0;
}
