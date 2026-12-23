// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23
// c-only: C++ forbids it in the front end or has its own rules
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: an ordering of two pointers
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int), int (*g)(int))
{
  return f < g;  // <- here
}
