// expect: rejected cerastes-unsupported_expression @ L13
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 C1: a constant that a header outside the verified files defines, and that a verified function reads, meets C1 as the program's own does (a list in parentheses holds no mark)
// NOT CONFIRMED (no encoder build): that today's encoder reads this system header object at all is not yet seen
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>
#include <sysfix_computed.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return sysfix_origin.x;  // <- here
}
