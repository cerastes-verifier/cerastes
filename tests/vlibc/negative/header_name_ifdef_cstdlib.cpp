// expect: rejected cerastes-verifier_header_name @ L7
// mode: c++20
// Pins: record 0083 item 10: `cerastes_old` behind a bare `<cstdlib>`, read by `defined`. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <cstdlib>

#if defined(cerastes_old)  // <- here
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
