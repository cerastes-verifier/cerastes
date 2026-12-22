// expect: error null-dereference @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_two_calls.c
// Pins: record 0076 item 6: each of two calls in one expression has its own `fp != NULL` row
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int compare(int (*f)(int), int (*g)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x) < g(x);  // <- here
}
