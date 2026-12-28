// expect: error division-by-zero @ L13
// mode: c23, c++20
#include <cerastes.h>

int limit[4];

// tag::bad[]
int share(int total, int k)
    CERASTES_REQUIRES(0 <= total && 0 <= k && k < 4)
    CERASTES_REQUIRES(cerastes_reads(limit))
    CERASTES_ENSURES(cerastes_reads(limit))
{
  return total / limit[k];
}
// end::bad[]
