#include <cerastes.h>
struct M { int k; int m[2][3]; };
int f(struct M *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s) && r == s->m[1][0] && s->k == cerastes_old(s->k))
{
  int *e = s->m[1] + 1;
  return *(e - 1);
}
