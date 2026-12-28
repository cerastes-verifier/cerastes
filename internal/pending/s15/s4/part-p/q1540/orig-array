// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: K as a global pointer's initial value (const int *gp = K;) is refused: the pointer would be read back from memory, where no holder knows what it points to
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the initializer
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};
static const int *gp = K;  // <- here

int f(void)
{
  return gp == 0 ? K[0] : 1;
}
