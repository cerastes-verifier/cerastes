#include <cerastes.h>
struct M { int k; int m[2][3]; };
int f(struct M *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  return *(s->m[0] + 3);
}
