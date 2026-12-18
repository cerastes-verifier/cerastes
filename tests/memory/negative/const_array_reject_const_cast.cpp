// expect: rejected cerastes-unsupported_expression @ L12
// mode: c++20
// twin: tests/memory/const_array_global_int.c
// Pins: C++: const_cast<int *>(K) is refused
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the cast
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f()
{
  int *p = const_cast<int *>(K);  // <- here
  return p[0];
}
