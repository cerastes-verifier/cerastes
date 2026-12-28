// expect: error postcondition @ L14
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_audit2_z2.cpp
// Pins: the twin of noreturn_gnu_type_audit2_z2: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <string>
#define ABS(a) ((a) < 0 ? -(a) : (a))
int f(int x)
    CERASTES_REQUIRES(x > -100)
    CERASTES_ENSURES(r, r > 0)
{
  int exit = x;
  return ABS(exit);
}
