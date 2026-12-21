#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
struct box { char **slot; };
void g2(struct box s, char **qq, char *q)
    CERASTES_REQUIRES(cerastes_owns(*s.slot))
    CERASTES_ENSURES(cerastes_owns(*s.slot) && *s.slot == cerastes_old(*s.slot) && *s.slot == q);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1]; struct box bx = { &p }; g2(bx, &p, &y[0]);
  return 1;
}
