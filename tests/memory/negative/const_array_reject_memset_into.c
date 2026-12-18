// expect: rejected incompatible_param @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: memset into a const array: the front end's #167 (argument of type const int * incompatible with void *): no byte-range call reaches the encoder
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected incompatible_param at the call
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
static const int K[3] = {1, 2, 3};

int main(void)
{
  memset(K, 0, 12);  // <- here
  return K[0];
}
