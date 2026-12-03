#include <cerastes.h>
struct S { int x; int b[3]; int y; };
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->b[2] == 9 && p->y == cerastes_old(p->y))
{
  *(p->b + 2) = 9;
}
