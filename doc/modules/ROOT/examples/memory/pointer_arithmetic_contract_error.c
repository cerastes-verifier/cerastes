// expect: error out-of-bounds @ L9
// mode: c23, c++20
// The contract of at() without `i < n`: the result p + i may pass the one-past-the-end address of the range. The function has no body here, so the contract is the only place that forms p + i; a caller makes it matter.
// tag::source[]
#include <cerastes.h>

const int *at(const int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p + i);

void caller(void)
{
  int a[4] = {5, 6, 7, 8};
  const int *e = at(a, 4, 2);
  (void)e;
}
// end::source[]
