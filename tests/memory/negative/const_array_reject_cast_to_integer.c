// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: K's address converted to an integer ((long)K): refused as every pointer-to-integer conversion is
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the cast
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

long f(void)
{
  return (long)K;  // <- here
}
