// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23
// c-only: C's compatible enumeration types
// twin: tests/memory/fnptr_signatures.c
// Pins: record 0076 item 3, 4: C's compatible types are not one type: a function that returns an enumeration, converted to `int (*)(void)`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum sign { MINUS = -1, PLUS = 1 };

enum sign get(void)
{
  return PLUS;
}

int use(void)
{
  int (*p)(void) = get;  // <- here
  return p();
}
