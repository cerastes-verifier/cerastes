#include <cerastes.h>
struct B { int d[2]; };
struct H { struct B *m; };
static struct B b1 = {{1, 2}};
int swapm(struct H *h, struct B *n)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->m) && cerastes_owns(*n))
    CERASTES_ENSURES(r, cerastes_owns(*h) && h->m == n && cerastes_owns(*n) && r == 0)
{
  h->m->d[0] = 5;
  h->m = n;
  return 0;
}
int main(void)
{
  struct B b2 = {{3, 4}};
  struct H h = {&b1};
  int r = swapm(&h, &b2) + b1.d[0];
  CERASTES_CHECK(r == 1);
  return r - 1;
}
