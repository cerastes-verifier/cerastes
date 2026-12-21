// expect: rejected cerastes-unsupported_expression @ L14
// expect: frontend-warning nonobject_pointer_arithmetic @ L14
// mode: c23
// c-only: C++ forbids it in the front end or has its own rules
// twin: tests/memory/fnptr_local_reassign.c
// Pins: record 0076 item Not built: `f++`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: C++ refuses `f++` in the front end (#852), so C only
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  f++;  // <- here
  return f != NULL;
}
