// expect: error precondition @ L21
// mode: c23, c++20
// twin: tests/scalar/call_void_macro.c
// Pins: 0012 item 6 and M4.5f5 session 3's item 1: the callee's `requires` (`v >= 0`) does not follow from the caller's (`x >= -5`), and the call is made through a function-like macro as a whole expression statement; one error, at the INVOCATION line (`TOUCH(x);`, invariant 7), not at the `#define`
// Pre-registered from the item-1 briefing (build/m4.5f5/s3/briefings/item1.md), before any run; one error, a precondition, at the invocation line (the driver may print a note at the macro's definition, which the harness ignores)
#include <cerastes.h>

void touch(int v)
    CERASTES_REQUIRES(v >= 0)
{
  CERASTES_CHECK(v >= 0);
  (void)v;
}

#define TOUCH(v) touch(v)

int use(int x)
    CERASTES_REQUIRES(x >= -5 && x < 2147483647)
    CERASTES_ENSURES(r, r == x + 1)
{
  TOUCH(x);
  return x + 1;
}
