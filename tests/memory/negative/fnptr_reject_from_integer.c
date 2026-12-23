// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: an integer cast to a function pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (*p)(int) = (int (*)(int))42;  // <- here
  return p != NULL;
}
