// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8, the shape row of an owned range of structures at an offset (`0 <= k`, and the range ending inside the block): the two calls at the bounds that the twins cross: `k = 0` through `&p[2]`, and an empty range that ends exactly at the end (`k = n`, count 0)
// Pre-registered from record 0065 item 8, before its first run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void at(struct P *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(&p[k], n))
    CERASTES_ENSURES(cerastes_owns_range(&p[k], n))
{
  (void)p;
  (void)n;
  (void)k;
}

void at_zero(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 5 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  at(&p[2], 2, 0);
}

void empty_at_end(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && n < 1000)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  at(p, 0, n);
}
