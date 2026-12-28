// expect: error postcondition @ L11
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_audit2_m7.cpp
// Pins: the twin of noreturn_gnu_type_audit2_m7: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <cstdlib>
#include <cassert>
#include <err.h>
#define DECL(n) int n = 0; n = n + 1; n = n - 1;
int f() CERASTES_ENSURES(r, r == 1) { DECL(exit) return exit; }
