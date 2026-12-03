#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
CERASTES_PURE int zero(const struct P *q)
{
  (void)q;
  return 0;
}
int f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  int z = zero(&p[n]);
  CERASTES_CHECK(zero(p) == 0);
  return z;
}
