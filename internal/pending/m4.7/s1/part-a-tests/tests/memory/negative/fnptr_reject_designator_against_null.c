// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item 4: a designator compared with a null constant: no operand gives it a type K
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: whether item 4 accepts it; a front-end warning about an address that is never null is possible
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  return inc != NULL;  // <- here
}
