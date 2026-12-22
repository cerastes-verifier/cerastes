// expect: error overflow @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_signatures.c
// Pins: record 0076 item 6: an argument of a call through a pointer has its own rows: `x + 1` may overflow
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int run(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x + 1);  // <- here
}
