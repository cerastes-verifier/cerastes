// expect: rejected cerastes-spec_call_in_code @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a designator of a `pure` function: a specification name in code
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE bool positive(int x)
{
  return x > 0;
}

int use(void)
{
  bool (*p)(int) = positive;  // <- here
  return p != NULL;
}
