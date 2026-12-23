// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23
// c-only: C's compatible enumeration types
// twin: tests/memory/fnptr_signatures.c
// Pins: record 0076 item 2, 3: the same pair as a value: it must not reach the other type
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum sign { MINUS = -1, PLUS = 1 };

int use(enum sign (*f)(void))
{
  int (*p)(void) = f;  // <- here
  return p != NULL;
}
