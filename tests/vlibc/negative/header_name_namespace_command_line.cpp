// expect: rejected cerastes-verifier_header_name @ none
// mode: c++20
// verify-options: -DNS=cerastes
// Pins: record 0083 item 10: the namespace named through a command-line macro, read from the text. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_namespace_after_include.cpp
#include <stdlib.h>

#ifndef NS
#define NS other
#endif
namespace NS {}

int arm(void)
{
  return 1;
}
