// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: &K of a const array (a pointer to an array) is refused: K and &K[i] are accepted (record 0075 item 11 (c))
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the address-of
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(void)
{
  (void)&K;  // <- here
  return K[0];
}
