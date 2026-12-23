// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_while_condition.c
// Pins: record 0076 item 2, 6: the call after the loop, where the condition is false
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int drain(void (*p)(void))
{
  int n = 1;
  CERASTES_INVARIANT(n == 1 || (p == NULL && n == 0))
  CERASTES_DECREASES(n)
  while (p) {
    p = NULL;
    n = 0;
  }
  p();  // <- here
  return n;
}
