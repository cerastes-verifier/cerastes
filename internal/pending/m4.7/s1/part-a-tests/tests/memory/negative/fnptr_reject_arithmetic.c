// expect: rejected cerastes-unsupported_expression @ L13
// expect: frontend-warning nonobject_pointer_arithmetic @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: `f + 1`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  return f + 1 != f;  // <- here
}
