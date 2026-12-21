#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct box { char *q; };

void tie(struct box *b, char *q)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b[0].q == cerastes_old(b[0].q) && b->q == q);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct box bx = { &x[1] };
  tie(&bx, &y[0]);
  return 1;
}
