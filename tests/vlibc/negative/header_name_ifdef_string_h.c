// expect: rejected cerastes-verifier_header_name @ L7
// mode: c23, c++20
// Pins: record 0083 item 10: `CERASTES_ENSURES` behind a bare `<string.h>` is a name only cerastes sees. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <string.h>

#ifdef CERASTES_ENSURES  // <- here
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
