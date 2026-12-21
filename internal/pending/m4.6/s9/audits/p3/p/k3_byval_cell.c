#include <cerastes.h>
#include <stddef.h>
struct box { char **slot; };
void g2(struct box s, char **qq, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*s.slot) && cerastes_owns(*qq))
    CERASTES_ENSURES(cerastes_owns(*s.slot) && cerastes_owns(*qq) && *s.slot == a && *qq == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL; struct box bx = { &p }; g2(bx, &p, &x[1], &y[0]);
  return 1;
}
