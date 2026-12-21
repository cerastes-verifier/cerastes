// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: an integer cast to a function pointer
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (*p)(int) = (int (*)(int))42;  // <- here
  return p != NULL;
}
