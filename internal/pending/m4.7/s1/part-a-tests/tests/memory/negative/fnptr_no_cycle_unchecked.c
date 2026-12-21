// expect: error null-dereference @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_no_cycle.c
// Pins: record 0076 item 7: the measured recursion without `f != NULL`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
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
