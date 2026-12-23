// expect: error null-dereference @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_no_cycle.c
// Pins: record 0076 item 7: the measured recursion without `f != NULL`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

unsigned rec(int (*f)(int), unsigned n)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  int r = f(1);  // <- here
  if (r > 0) {
    return rec(f, n - 1U);
  }
  return 0U;
}
