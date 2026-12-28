// expect: rejected cerastes-verifier_header_name @ L7
// mode: c23, c++20
// Pins: record 0083 item 10: a name in the replacement list of a macro of the program's is a read, where the program's own include does not stand before it. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>

#define GUARD CERASTES_H  // <- here

int arm(void)
{
  return 1;
}
