// expect: error postcondition @ L12
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_pack.c
// Pins: the same unit claiming the packed size, 5: the header's pop is read, so the structure has 8 bytes and the claim is wrong, at the return
// Expectation written before the first run
#include <cerastes.h>
#include <sysfix_pragma_pack.h>
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  return sizeof(struct sysfix_after);  // <- here
}
