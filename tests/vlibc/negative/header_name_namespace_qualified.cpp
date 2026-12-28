// expect: rejected cerastes-verifier_header_name @ L7
// mode: c++20
// Pins: record 0083 item 10: the namespace `cerastes` without the build's `<cerastes.h>`: a declaration by a qualified name. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_namespace_after_include.cpp
#include <stdlib.h>

template <class T> bool cerastes::live(const T*) noexcept;  // <- here

int arm(void)
{
  return 1;
}
