// expect: error precondition @ L22
// mode: c23, c++20
// twin: tests/scalar/call_void_macro.c
// Pins: M4.5f5 session 3's item 1: the constant argument `TOUCH(-1);` breaks the callee's `requires v >= 0` (the positive's `TOUCH(1);` meets it); the first invocation (`TOUCH(x);`) is fine; one error, at the invocation line of the second
// Pre-registered from the item-1 briefing (build/m4.5f5/s3/briefings/item1.md), before any run; one error, a precondition, at the line of `TOUCH(-1);`
#include <cerastes.h>

void touch(int v)
    CERASTES_REQUIRES(v >= 0)
{
  CERASTES_CHECK(v >= 0);
  (void)v;
}

#define TOUCH(v) touch(v)

int use(int x)
    CERASTES_REQUIRES(x >= 0 && x < 2147483647)
    CERASTES_ENSURES(r, r == x + 1)
{
  TOUCH(x);
  TOUCH(-1);
  return x + 1;
}
