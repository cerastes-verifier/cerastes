#include <cerastes.h>
#include <stddef.h>
struct box { char **s1; char **s2; };
void g2(struct box s, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*s.s1) && cerastes_owns(*s.s2))
    CERASTES_ENSURES(cerastes_owns(*s.s1) && cerastes_owns(*s.s2) && *s.s1 == a && *s.s2 == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL; struct box bx = { &p, &p }; g2(bx, &x[1], &y[0]);
  return 1;
}
