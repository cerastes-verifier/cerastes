#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
struct S { char *q; }; struct H { struct S *h; };
void g2(struct H s, struct S *p, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*s.h) && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*s.h) && cerastes_owns(*p) && s.h->q == a && p->q == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct S t = { NULL }; struct H hh = { &t }; g2(hh, &t, &x[1], &y[0]);
  return 1;
}
