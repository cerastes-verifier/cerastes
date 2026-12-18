// expect: rejected expr_not_a_modifiable_lvalue @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_local.c
// Pins: a write to a local const array is the front end's error too (a local const array is ordinary storage, but const)
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected expr_not_a_modifiable_lvalue at the store
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  const int a[3] = {1, 2, 3};
  a[0]++;  // <- here
  return a[1];
}
