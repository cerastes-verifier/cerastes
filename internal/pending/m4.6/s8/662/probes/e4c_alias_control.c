// probe e4 control (no r == a: the write through q is refused): the residual of the constructive form: the contract names a; an honest `return a == b ? b : a;` returns b (another object) when the addresses are equal
#include <cerastes.h>

char *g(char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_live(b))
    CERASTES_ENSURES(r, cerastes_owns(*a) && cerastes_live(b));

int f(void)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = g(&y[0], &x[1]);
  *q = 1;
  return y[0];
}
