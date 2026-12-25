// expect: error permission @ L12
// mode: c++20
// twin: tests/memory/const_conv_cpp_casts.cpp
// Pins: a write through `const_cast` into a frozen local
// Pre-registered from record 0078 item 3 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

void f()
{
  const int k = 1;
  *const_cast<int *>(&k) = 2;  // <- here
}
