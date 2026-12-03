#include <cerastes.h>
struct S { int x; int b[3]; int y; };
int f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  int *e = p->b + 3;
  return *(e - 4);
}
