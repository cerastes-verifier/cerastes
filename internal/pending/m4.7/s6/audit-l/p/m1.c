#include "base.h"
void keep_pm(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  (void)a;
  (void)m;
}

void pm_null_one_unit(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  keep_pm(&x, NULL); /*F permission*/
  nodes_dispose(x);
}

void pm_null_two_units(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(NULL));
  keep_pm(&x, NULL);
  nodes_dispose(x);
  struct node *z = NULL;
  CERASTES_UNFOLD(nodes(z));
}

void pm_copy_before(void)
{
  struct node *e = nodes_nil();
  struct node *l = nodes_cons(e, 1);
  struct node *x = l;
  keep_pm(&x, l); /*F permission*/
  nodes_dispose(l);
}

void k_check_local2(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  struct node *t = *a;
  struct node *u = m;
  CERASTES_CHECK(nodes_count(t) >= 0);
  CERASTES_CHECK(nodes_count(u) >= 0);
  CERASTES_CHECK(nodes_count(m) >= 0);
  CERASTES_CHECK(nodes_count(t) > 0); /*F check*/
}
