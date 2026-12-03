#include <cerastes.h>
struct S { int x; int b[3]; int y; };
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *(p->b + 3) = 9;
}
