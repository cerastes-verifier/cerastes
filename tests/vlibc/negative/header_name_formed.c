// expect: rejected cerastes-verifier_header_name @ L12
// mode: c23, c++20
// Pins: record 0083 item 10: a name formed by `##` is read: `CAT(vlibc_, abs)` names vlibc's function, which only cerastes sees. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>

#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)

int arm(void)
{
  return CAT(vlibc_, abs)(1);  // <- here
}
