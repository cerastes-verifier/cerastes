// expect: rejected cerastes-unsupported_expression @ L12
// mode: c++20
// twin: tests/memory/const_array_global_int.c
// Pins: C++: a store through const_cast<int &>(K[0]) is refused (an assignment to anything but a local variable): the lvalue cast does not reach a store
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the assignment
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f()
{
  const_cast<int &>(K[0]) = 5;  // <- here
  return K[0];
}
