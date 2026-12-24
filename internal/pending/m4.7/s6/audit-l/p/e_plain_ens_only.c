#include "base.h"
void split(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && *a == m)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  (void)m;
  *a = NULL;
  CERASTES_FOLD(nodes(NULL));
}
struct node *pop_all(struct node **a)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a))
    CERASTES_ENSURES(r, cerastes_owns(*a) && nodes(*a) && nodes(r))
{
  struct node *r = *a;
  *a = NULL;
  CERASTES_FOLD(nodes(NULL));
  return r;
}
struct node *pop_all_wrong(struct node **a)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a))
    CERASTES_ENSURES(r, cerastes_owns(*a) && nodes(*a) && nodes(r))
{
  struct node *r = *a;
  return r; /*F permission*/
}
void use(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *r = pop_all(&x);
  nodes_dispose(r);
  nodes_dispose(x);
}
