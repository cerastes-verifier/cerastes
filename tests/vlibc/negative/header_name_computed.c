// expect: rejected cerastes-verifier_header_name @ L8
// mode: c23, c++20
// Pins: record 0083 item 10: a header name that comes from a macro counts not at all: `#include H` with `H` `"stdlib.h"`. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#define H "stdlib.h"
#include H

#ifdef VLIBC_STDLIB_H  // <- here
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
