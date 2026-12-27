// expect: rejected cerastes-program_macro_in_system_file @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_pack.c
// Pins: 0011 item 4 (Audit V note 9): the program's `pop` is expanded in the words of a system header's `#pragma pack(pop)`. The front end and clang then give the structure after it 5 bytes and gcc 8, so cerastes would check another program than the one gcc builds
// Expectation from record 0011 item 4, written before the first run
#include <cerastes.h>
#define pop push  // <- here
#include <sysfix_pragma_pack.h>
int f(void)
    CERASTES_ENSURES(r, r == 8)
{
  return sizeof(struct sysfix_after);
}
