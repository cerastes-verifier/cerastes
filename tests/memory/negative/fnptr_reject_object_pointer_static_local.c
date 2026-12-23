// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23
// c-only: the cast of a function's address is no constant expression in C++
// twin: tests/memory/global_pointer_global.c
// Pins: record 0076 item 4, Not built: a function's address as the initial value of a `static` local (an object pointer: never built)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int target(void)
{
  return 1;
}

int use(void)
{
  static int *p = (int *)target;  // <- here
  return p == NULL;
}
