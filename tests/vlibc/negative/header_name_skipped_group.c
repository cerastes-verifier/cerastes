// expect: rejected cerastes-verifier_header_name @ L8
// mode: c23, c++20
// Pins: record 0083 item 10: a name in a group that the preprocessor skips is read. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>

#if 0
int x = CERASTES_H;  // <- here
#endif

int arm(void)
{
  return 1;
}
