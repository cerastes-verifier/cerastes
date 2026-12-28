// expect: error postcondition @ L14
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_audit2_z5.cpp
// Pins: the twin of noreturn_gnu_type_audit2_z5: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <string>
void log_all(const char* name, int (*exit)(int), int err);
struct S { int (*exit)(int); };
typedef int (*abort_fn)(int abort);
int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 0;
}
