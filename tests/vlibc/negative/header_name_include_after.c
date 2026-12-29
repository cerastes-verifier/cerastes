// expect: rejected cerastes-verifier_header_name @ L7
// mode: c23, c++20
// Pins: record 0083 item 10: a read stands after the line that counts: here the program's own include comes after the token. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>

#ifdef CERASTES_H  // <- here
#define ARM 1
#else
#define ARM 2
#endif

#include <cerastes.h>

int arm(void)
{
  return ARM;
}
