// expect: rejected cerastes-verifier_header_name @ L7
// mode: c++20
// Pins: record 0083 item 10: `<vlibc/cstdlib>` counts for its own guard alone: in a build its `#include <stdlib.h>` finds the platform's header, so `CERASTES_H` is not there. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_vlibc_cstdlib_own_guard.cpp
#include <vlibc/cstdlib>

#ifdef CERASTES_H  // <- here
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
