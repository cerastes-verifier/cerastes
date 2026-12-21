// expect: error function-type @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: a function converted twice is reported once, at its first conversion
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int use(void)
{
  int (*p)(int) = pos;  // <- here
  int (*q)(int) = pos;
  int a = p(1);
  int b = q(1);
  return a == b;
}
