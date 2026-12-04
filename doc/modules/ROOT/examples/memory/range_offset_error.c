// expect: error permission @ L20
// mode: c23, c++20
// The callee takes n elements from element 1; the caller holds m elements and lends n = m, one too many.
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
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  set_two(q, m); // <- error
}
// end::source[]
