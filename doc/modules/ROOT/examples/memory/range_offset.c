// expect: verified
// expect: native-ok
// mode: c23, c++20
// A function that owns the range starting at element 1, and a caller that keeps element 0 for itself.
// tag::source[]
#include <cerastes.h>

void set_two(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == 10 && p[2] == 20)
{
  (void)n;
  p[1] = 10;
  p[2] = 20;
}

void caller(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 3 <= m)
    CERASTES_ENSURES(cerastes_owns_range(q, m) && q[0] == cerastes_old(q[0]) && q[1] == 10 && q[2] == 20)
{
  set_two(q, m - 1);
}
// end::source[]
