// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23
// c-only: C's compatible enumeration types
// twin: tests/memory/fnptr_conditional_null.c
// Pins: record 0076 item 3: the arms of `?:` have different types that the front end takes as compatible, and `?:` is typed by its first arm: each arm is compared with the destination
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum sign { MINUS = -1, PLUS = 1 };

int use(int c, enum sign (*f)(void), int (*g)(void))
{
  int (*p)(void) = c != 0 ? g : f;  // <- here
  return p != NULL;
}
