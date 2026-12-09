// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0012 item 6 and M4.5f5 session 3's item 1 (the owner's, internal/questions.md, "M4.5f5 session 2's close", question 3): a void function called through a function-like macro as a whole expression statement (`TOUCH(x);` with `#define TOUCH(v) touch(v)`) is the call `touch(x);`: its `requires` is asserted at the invocation and holds here; a constant argument (`TOUCH(1);`) and two invocations in a row verify too
// Pre-registered from the item-1 briefing (build/m4.5f5/s3/briefings/item1.md), before any run; verifies in both modes (today the program is refused with two errors: the value of a void call is used, at the #define, and an expression of type void that is not a call, at the invocation)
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
  TOUCH(1);
  TOUCH(x + 1);
  return x + 1;
}
