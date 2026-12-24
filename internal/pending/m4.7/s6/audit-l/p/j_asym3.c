#include "base.h"
struct node *k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(r, cerastes_owns(*a) && nodes(*a) && nodes(r))
{
  struct node *t = *a;
  *a = m;
  return t;
}
void use(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *m = nodes_nil();
  struct node *r = k(&x, m);
  nodes_dispose(r);
  nodes_dispose(x);
}
void use_same_two_units(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(x));
  struct node *r = k(&x, x);
  nodes_dispose(r);
  nodes_dispose(x);
}
void use_vac(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *m = nodes_nil();
  struct node *r = k(&x, m);
  CERASTES_CHECK(false); /*F check*/
  nodes_dispose(r);
  nodes_dispose(x);
}
