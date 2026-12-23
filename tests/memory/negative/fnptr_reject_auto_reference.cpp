// expect: rejected cerastes-unsupported_type @ L11
// expect: rejected cerastes-unsupported_expression @ L12
// twin: tests/memory/fnptr_auto.c
// Pins: record 0076 Not built (M7): `auto &` over a function pointer is a reference, not the `auto` local of question 740 (a)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

bool by_reference(int (*f)(int))
{
  auto &r = f;  // <- here
  return r != nullptr;
}
