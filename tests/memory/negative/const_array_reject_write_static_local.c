// expect: rejected expr_not_a_modifiable_lvalue @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: the same for a static const local array
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: rejected expr_not_a_modifiable_lvalue at the store
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  static const int T[3] = {1, 2, 3};
  T[1] += 2;  // <- here
  return T[0];
}
