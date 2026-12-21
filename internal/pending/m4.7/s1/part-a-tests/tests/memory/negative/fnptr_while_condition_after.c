// expect: error null-dereference @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_while_condition.c
// Pins: record 0076 item 2, 6: the call after the loop, where the condition is false
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void drain(void (*p)(void))
{
  while (p) {
    p = NULL;
  }
  p();  // <- here
}
