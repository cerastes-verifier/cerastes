// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: return K (a pointer to K returned: no holder reads it back) is refused
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the return
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

const int *get(void)
{
  return K;  // <- here
}
