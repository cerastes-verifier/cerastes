// expect: error function-type:precondition @ L24
// expect: error function-type:precondition @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: two implementers that need more: one `function-type` each, at each one's conversion
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int small(int x)
    CERASTES_REQUIRES(x < 10)
{
  return x;
}

int use(int c)
{
  int (*p)(int) = pos;  // <- here
  if (c != 0) {
    p = small;  // <- here
  }
  return p(1);
}
