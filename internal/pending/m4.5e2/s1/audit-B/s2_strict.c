// audit B probe: --strict-init, a marked global, a marked member, and the alias routes
#include <cerastes.h>
#include <stddef.h>

void init(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0);

struct T {
  int *q CERASTES_REF_TO_UNINIT;
  int k;
};

CERASTES_REF_TO_UNINIT static int *gq = NULL;

void a_global_step(void)
    CERASTES_REQUIRES(cerastes_owns(gq))
    CERASTES_ENSURES(cerastes_owns(gq))
{
  gq++;
}

void b_member_step(struct T *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  t->q += 1;
}

void c_member_value(struct T *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  int *w = t->q--;
  (void)w;
}

int d_alias_store_preexisting(void)
{
  CERASTES_UNINIT int x;
  int y = 0;
  CERASTES_REF_TO_UNINIT int *q = &x;
  int **qq = &q;
  *qq = &y;
  init(q);
  x = 0;
  return x + y;
}

int e_alias_step_to_init(void)
{
  CERASTES_UNINIT int x[2];
  CERASTES_REF_TO_UNINIT int *q = x;
  x[1] = 5;
  int **qq = &q;
  (*qq)++;
  init(q);
  return x[1];
}
