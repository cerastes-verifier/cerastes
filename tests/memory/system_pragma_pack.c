// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// Pins: a system header's own `#pragma pack(push, 1)` and `#pragma pack(pop)` are accepted, and the structure after the pop has its ordinary layout: the positive beside negative/system_pragma_pack_program_macro.c, without its `#define`. No other test held a system header that packs. The fixture header is scripts/testdata/system_fixture/include/sysfix_pragma_pack.h
// Expectation from record 0011 item 4 (a program macro inside a trusted file is what is refused), written before the first run
#include <cerastes.h>
#include <sysfix_pragma_pack.h>
int f(void)
    CERASTES_ENSURES(r, r == 8)
{
  return sizeof(struct sysfix_after);
}
