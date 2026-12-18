// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: K == p (K's address compared) is refused
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the comparison
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int same(const int *p)
{
  return p == K;  // <- here
}
