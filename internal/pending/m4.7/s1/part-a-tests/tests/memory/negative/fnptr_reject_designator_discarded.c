// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item 4: a designator that stands at no conversion site
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag; EDG may say nothing or warn about the unused value
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void use(void)
{
  (void)inc;  // <- here
}
