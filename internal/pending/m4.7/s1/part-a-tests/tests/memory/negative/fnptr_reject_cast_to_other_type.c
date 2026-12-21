// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a cast of a designator to another function type
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  long (*p)(long) = (long (*)(long))inc;  // <- here
  return p != NULL;
}
