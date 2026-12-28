// expect: rejected cerastes-verifier_header_name @ L6
// mode: c23, c++20
// Pins: record 0083 item 10: a write is a read: `#define CERASTES_H` before the program's own include makes the build's include empty (the advisor's B2). Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>
#define CERASTES_H  // <- here
#include <cerastes.h>

#ifdef cerastes_old
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
