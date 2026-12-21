// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23
// c-only: C++ forbids it in the front end or has its own rules
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: an ordering of two pointers
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag (the front end prints nothing in C23)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int), int (*g)(int))
{
  return f < g;  // <- here
}
