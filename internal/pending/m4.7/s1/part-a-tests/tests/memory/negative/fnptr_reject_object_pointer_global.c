// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23
// c-only: the cast of a function's address is no constant expression in C++
// twin: tests/memory/global_pointer_global.c
// Pins: record 0076 item 4, Not built: a function's address as the initial value of a global (an object pointer: never built)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: that the address reaches `address_target` and is reported once, at the declaration
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int target(void)
{
  return 1;
}

static int *gp = (int *)target;  // <- here

int use(void)
{
  return gp == NULL;
}
