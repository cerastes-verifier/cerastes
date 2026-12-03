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
struct P *f(struct P *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  switch (k) {
  case 0:
    return &p[0];
  case 1:
    return &p[n];
  default:
    return NULL;
  }
}
