// expect: error null-dereference @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_loop_call.c
// Pins: record 0076 item 6: the same loop without `f != NULL`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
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
