// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a cast of a pointer value to another function type: a value of one type never reaches another
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  long (*p)(long) = (long (*)(long))f;  // <- here
  return p != NULL;
}
