#include <cerastes.h>
#include <stddef.h>
struct S { char *q; };
void g2(struct S *p, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->q == a && (p + 0)->q == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct S s = { NULL }; g2(&s, &x[1], &y[0]);
  return 1;
}
