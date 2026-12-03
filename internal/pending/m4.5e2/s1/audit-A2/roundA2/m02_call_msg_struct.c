#include <cerastes.h>
struct P { int x; int y; };
void setx(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(q->x))
    CERASTES_ENSURES(cerastes_owns(q->x))
{
  q->x = 1;
}
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  setx(p + 2);
}
