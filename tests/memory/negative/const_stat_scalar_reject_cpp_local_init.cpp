// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c++20
// twin: tests/memory/const_stat_scalar_constexpr.cpp
// Pins: a C++ `static const` local whose initializer names a local stays refused (record 0078 item 4)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int n)
{
  static const int k = n;  // <- here
  const int *p = &k;
  return *p;
}

int main()
{
  return 0;
}
