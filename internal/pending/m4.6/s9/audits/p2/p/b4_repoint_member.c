#include <cerastes.h>
#include <stddef.h>
struct box { char **slot; };
void f5(struct box *bx, char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*bx) && cerastes_owns(*bx->slot) && cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*bx) && cerastes_owns(*pp) && bx->slot == pp && *pp == cerastes_old(*pp) && *bx->slot == q);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  char *c1 = NULL;
  struct box b = { &c1 };
  f5(&b, &p, &y[0]);
  return 1;
}
