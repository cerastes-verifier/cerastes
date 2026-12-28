// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8), Audit X2's z1.cpp: a macro that uses its argument twice, over the program's own parameter `err` beside <err.h>.  Accepted before (8).
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <cstdlib>
#include <string>
#include <err.h>
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int f(int err)
    CERASTES_ENSURES(r, r >= err)
{
  return MAX(err, 0);
}
