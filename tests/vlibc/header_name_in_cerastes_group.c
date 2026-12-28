// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the refusals of record 0083 item 10 are rejected tests (negative/header_name_*)
// Pins: record 0083 item 10: the pattern of a real user: the include under `#ifdef __CERASTES__`, with the annotation macros defined to nothing for another compiler. Another compiler reads the `#else` group and the same function.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include <stdlib.h>
#ifdef __CERASTES__
#include <cerastes.h>
#else
#define CERASTES_ENSURES(...)
#endif

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
