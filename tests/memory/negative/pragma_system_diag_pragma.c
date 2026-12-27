// expect: rejected cerastes-diagnostic_pragma_in_verify @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment, item 5 (question 1043): EDG's own diagnostic pragma is refused wherever the front end runs one, a system file included, at the `#include` of the verified file that reaches it: the pragma outlives its header and would silence the errors the driver raises
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code
#include <cerastes.h>
#include <sysfix_diag_pragma.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
