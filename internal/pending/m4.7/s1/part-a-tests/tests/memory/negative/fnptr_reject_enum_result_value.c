// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23
// c-only: C's compatible enumeration types
// twin: tests/memory/fnptr_signatures.c
// Pins: record 0076 item 2, 3: the same pair as a value: it must not reach the other type
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag; the case item 3 must catch in `check.cpp` as well
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum sign { MINUS = -1, PLUS = 1 };

int use(enum sign (*f)(void))
{
  int (*p)(void) = f;  // <- here
  return p != NULL;
}
