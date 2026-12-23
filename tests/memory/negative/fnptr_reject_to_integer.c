// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: a conversion to an integer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  long n = (long)f;  // <- here
  return n == 0;
}
