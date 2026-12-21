// expect: rejected cerastes-unsupported_type @ L17
// mode: c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a reference to a function (M7)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag and which line when the reference is also called
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(int x)
{
  int (&r)(int) = inc;  // <- here
  return r(x);
}
