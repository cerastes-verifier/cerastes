// expect: rejected cerastes-verifier_header_name @ L7
// mode: c++20
// Pins: record 0083 item 10: the namespace `cerastes` without the build's `<cerastes.h>`: `namespace cerastes::x` defines the namespace too. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_namespace_after_include.cpp
#include <stdlib.h>

namespace cerastes::extra {}  // <- here

int arm(void)
{
  return 1;
}
