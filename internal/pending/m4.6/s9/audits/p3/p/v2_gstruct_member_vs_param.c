#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
struct S { char *q; }; struct S gs;
void g2(struct S *p, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(gs) && p == &gs)
    CERASTES_ENSURES(cerastes_owns(gs) && gs.q == a && p->q == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  g2(&gs, &x[1], &y[0]);
  return 1;
}
