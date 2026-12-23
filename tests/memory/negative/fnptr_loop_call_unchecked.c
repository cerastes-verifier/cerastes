// expect: error null-dereference @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_loop_call.c
// Pins: record 0076 item 6: the same loop without `f != NULL`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void each(void (*f)(int), int n)
    CERASTES_REQUIRES(0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    f(i);  // <- here
  }
}
