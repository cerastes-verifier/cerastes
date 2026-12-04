// expect: verified
// expect: native-ok
// mode: c23, c++20
// One element of an array: a setter that owns it, a getter that reads it, and a caller that holds the range.
// tag::source[]
#include <cerastes.h>

void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v)
{
  p[i] = v;
}

int get_at(const int *p, int i)
    CERASTES_REQUIRES(cerastes_reads(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_reads(p[i]) && r == p[i])
{
  return p[i];
}

int caller(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n) && r == 5)
{
  (void)n;
  set_at(q, 2, 5);
  return get_at(q, 2);
}
// end::source[]
