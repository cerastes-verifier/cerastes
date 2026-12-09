// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5f5 session 3's item 1 (the tk_void half; re-read I1b, note 4): a NON-void call through a function-like macro as a whole expression statement (`#define VAL(x) val(x)`, `VAL(1);`, `val` returns `int` and has `requires x >= 0`) is not a void call, so item 1's peel does not apply; this pins what the base does with it, which the fixed binary must keep
// Pre-registered from the item-1 re-read (build/m4.5f5/s3/auditor-report-1.md), before any run in the suite; the expectation was set from the output of the base binary (build/m4.5f5/s3/base/bin/cerastes) and the fixed one (build/cerastes), which agree in both modes: verified (the coordinator's instruction: pin what the base does)
#include <cerastes.h>

int val(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

#define VAL(x) val(x)

void use(int c)
    CERASTES_REQUIRES(c >= 0)
{
  VAL(c);
}
