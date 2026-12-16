// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23
// c-only: a compound literal is C (C++ has no compound literals)
// twin: tests/memory/array_compound_literal.c
// Pins: Commit R's audit (should-fix 2; home M8, listed as a deviation of session 1): an array compound literal initialized from a string literal is refused ("decision 0063 item 12")
// Pre-registered from record 0075 "Not built", before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  char *p = (char[]){"abc"};  // <- here
  return p[0];
}
