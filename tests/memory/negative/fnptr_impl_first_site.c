// expect: error function-type:precondition @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: a function converted twice is reported once, at its first conversion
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
