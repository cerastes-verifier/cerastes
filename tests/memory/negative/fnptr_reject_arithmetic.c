// expect: rejected cerastes-unsupported_expression @ L12
// expect: frontend-warning nonobject_pointer_arithmetic @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: `f + 1`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  return f + 1 != f;  // <- here
}
