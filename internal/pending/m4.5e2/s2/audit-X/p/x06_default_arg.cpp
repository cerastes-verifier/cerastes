#include <cerastes.h>
struct P {
  int x;
  int y;
};
void sinkd(P * = nullptr)
{
}
void ok(P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  sinkd();
  sinkd(&p[0]);
  sinkd(p);
}
void bad(P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  sinkd(&p[n]);
}
