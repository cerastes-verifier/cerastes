// expect: error precondition @ L20
// mode: c23, c++20
// twin: tests/scalar/call_value_macro.c
// Pins: M4.5f5 session 3's item 1 (the tk_void half; re-read I1b, note 4): the same non-void call through a function-like macro as a whole statement, with the caller's `requires` (`c >= -5`) weaker than the callee's (`x >= 0`): one `precondition` at the INVOCATION line (`VAL(c);`), not at the `#define`; pinned as the base does it (base and fixed binary agree)
// Pre-registered from the item-1 re-read, before any run in the suite; the line is the one both binaries printed (`error: precondition: the precondition of `val` may not hold` at the invocation, a note at the callee's `requires`)
#include <cerastes.h>

int val(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

#define VAL(x) val(x)

void use(int c)
    CERASTES_REQUIRES(c >= -5)
{
  VAL(c);  // <- here
}
