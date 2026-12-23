// expect: rejected cerastes-unsupported_expression @ L13
// expect: frontend-warning nonobject_pointer_arithmetic @ L13
// mode: c23
// c-only: C++ forbids it in the front end or has its own rules
// twin: tests/memory/fnptr_local_reassign.c
// Pins: record 0076 item Not built: `f++`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  f++;  // <- here
  return f != NULL;
}
