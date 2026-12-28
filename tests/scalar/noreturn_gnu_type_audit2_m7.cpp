// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8), Audit X2's m7.cpp: a macro that declares and uses its argument, `DECL(exit)`, beside <cstdlib> and <err.h>.  Accepted before (8).
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <cstdlib>
#include <cassert>
#include <err.h>
#define DECL(n) int n = 0; n = n + 1; n = n - 1;
int f() CERASTES_ENSURES(r, r == 0) { DECL(exit) return exit; }
