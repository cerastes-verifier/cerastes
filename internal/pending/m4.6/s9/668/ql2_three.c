#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void set2(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q) && *p == 7 && *q == 8)
{
  *p = 7;
  *q = 8;
}

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  int x = 0;
  (void)K[i];
  set2(p, &x);
}

void g(int *p, int *r, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(*p) && cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*r) && *p == 7 && *r == 8)
{
  (void)K[i];
  set2(p, r);
}

int main(void)
{
  return 0;
}
