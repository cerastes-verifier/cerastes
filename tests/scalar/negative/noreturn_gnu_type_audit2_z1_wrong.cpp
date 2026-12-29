// expect: error postcondition @ L14
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_audit2_z1.cpp
// Pins: the twin of noreturn_gnu_type_audit2_z1: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <cstdlib>
#include <string>
#include <err.h>
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int f(int err)
    CERASTES_ENSURES(r, r > err)
{
  return MAX(err, 0);
}
