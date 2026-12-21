// expect: error null-dereference @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_call_void.c
// Pins: record 0076 item 6: a call of a local that holds the null constant
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void use(void)
{
  void (*p)(void) = NULL;
  p();  // <- here
}
