// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: free((void *)K): refused (free of a pointer to a const object, decision 0047 item 2)
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the call
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
static const int K[3] = {1, 2, 3};

int main(void)
{
  free((void *)K);  // <- here
  return K[0];
}
