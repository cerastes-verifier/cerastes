// expect: verified
// expect: native-ok
// mode: c23, c++20
// The same program with the header included by quotes: the front end reads it as the program's own file, and it verifies.
// The twin of system_route_rejected.c (the include line only).
// tag::source[]
#include <cerastes.h>

#include "../../../../../tests/scalar/headers/sysroute_free.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0 && x < 500)
    CERASTES_ENSURES(r, r == x + 2)
{
  return sysroute_inc(sysroute_inc(x));
}
// end::source[]
