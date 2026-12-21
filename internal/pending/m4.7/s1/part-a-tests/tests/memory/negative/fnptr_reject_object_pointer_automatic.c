// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23
// c-only: the cast of a function's address is no constant expression in C++
// twin: tests/memory/global_pointer_global.c
// Pins: record 0076 item 4, Not built: a function's address as the initial value of an automatic pointer (an object pointer: never built)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: whether the reader of an automatic initializer meets the folded address or the cast node
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int target(void)
{
  return 1;
}

int use(void)
{
  int *p = (int *)target;  // <- here
  return p == NULL;
}
