#include "base.h"
CERASTES_PREDICATE bool cell(struct node *c);
CERASTES_PREDICATE bool cell(struct node *c)
{
  return cerastes_owns_block(c);
}
void keepc(struct node *a, struct node *c)
    CERASTES_REQUIRES(nodes(a) && cell(c))
    CERASTES_ENSURES(nodes(a) && cell(c))
{
  (void)a;
  (void)c;
}
void keepcc(struct node *a, struct node *c)
    CERASTES_REQUIRES(cell(a) && cell(c))
    CERASTES_ENSURES(cell(a) && cell(c))
{
  (void)a;
  (void)c;
}
void keepcp(struct node **a, struct node **c)
    CERASTES_REQUIRES(cerastes_owns(*a) && cell(*a) && cerastes_owns(*c) && cell(*c))
    CERASTES_ENSURES(cerastes_owns(*a) && cell(*a) && cerastes_owns(*c) && cell(*c))
{
  (void)a;
  (void)c;
}
