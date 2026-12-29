// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8), Audit X2's z2.cpp: a macro that uses its argument twice, over a local `exit`.  Accepted before (8).
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <string>
#define ABS(a) ((a) < 0 ? -(a) : (a))
int f(int x)
    CERASTES_REQUIRES(x > -100)
    CERASTES_ENSURES(r, r >= 0)
{
  int exit = x;
  return ABS(exit);
}
