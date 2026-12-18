// expect: rejected expr_not_a_modifiable_lvalue @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: a store to a const array's element is the front end's error #137 (expression must be a modifiable lvalue): no store reaches the encoder
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: rejected expr_not_a_modifiable_lvalue at the store
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int main(void)
{
  K[0] = 5;  // <- here
  return K[1];
}
