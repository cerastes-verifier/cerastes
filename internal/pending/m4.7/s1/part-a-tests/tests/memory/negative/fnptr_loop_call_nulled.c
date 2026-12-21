// expect: error null-dereference @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_loop_call.c
// Pins: record 0076 item 6: the pointer is set to null in an iteration: the loop knows nothing about it at its head without an invariant
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void visit(int i)
{
  (void)i;
}

void each(int n)
    CERASTES_REQUIRES(0 <= n)
{
  void (*f)(int) = visit;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    f(i);  // <- here
    f = NULL;
  }
}
