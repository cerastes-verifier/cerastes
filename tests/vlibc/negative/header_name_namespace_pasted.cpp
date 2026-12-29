// expect: rejected cerastes-verifier_header_name @ L8
// mode: c++20
// Pins: record 0083 item 10: the namespace named by a pasted token. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_namespace_after_include.cpp
#include <stdlib.h>

#define PASTE(a, b) a##b
namespace PASTE(cer, astes) {}  // <- here

int arm(void)
{
  return 1;
}
