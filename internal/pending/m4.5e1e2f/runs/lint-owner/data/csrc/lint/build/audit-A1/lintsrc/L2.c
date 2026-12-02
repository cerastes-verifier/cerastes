#include <cerastes.h>

struct B {
  int n;
  int a[4];
};

int fb(struct B *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == 2)
{
  q->a[3] = 2;
  return q->a[3];
}

int rb(struct B *q)
    CERASTES_REQUIRES(cerastes_owns_range(q, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(q, 2) && r == 1)
{
  q[1].a[3] = 1;
  return q[1].a[3];
}
