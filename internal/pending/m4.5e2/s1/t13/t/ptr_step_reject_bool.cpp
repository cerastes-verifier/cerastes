// expect: rejected cerastes-unsupported_expression @ L10
// mode: c++20
// twin: tests/memory/ptr_step_local.c
// Pins: 0065 item 6 (question 472; P86 (a) R-a2): b += p with a bool target is padd_assign over a bool in C++: rejected (unsupported_expression, M8): the encoder tests the target's type
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>

bool flip(bool b, int *p)
{
  b += p;  // <- here
  return b;
}
