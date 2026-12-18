// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a pointer to K stored through a pointer (*pp = K) is refused: it would be read back from memory, where no holder knows what it points to
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the store
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(void)
{
  const int *p = 0;
  const int **pp = &p;
  *pp = K;  // <- here
  return K[0];
}
