// expect: error conversion @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_arg_conversion.c
// Pins: record 0076 item 6: an `int` argument for an `unsigned char` parameter of the type, with no bound
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int pass(unsigned char (*f)(unsigned char), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);  // <- here
}
