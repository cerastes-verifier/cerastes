// expect: rejected cerastes-ambiguous_source_text @ L12
// expect: rejected cerastes-ambiguous_source_text @ L17
// mode: c23
// c-only: the suffix `wb` is C23; C++ has no such constant
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) question 1713: the suffix `wb` pasted onto 0x8000000000000000, in a system list and on the program's own line. GCC and Clang read a signed `_BitInt` constant that the condition converts otherwise than the front end did (cerastes verified the true branch of `-1 <`). C only: C++ has no `wb`
// Pre-registered from record 0011 item 4 (f) as narrowed by question 1713, before the build with the narrowed rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if -1 < SYSFIX_WB  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if -1 < SYSFIX_WB_C(0x8000000000000000)  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return SEEN_A + SEEN_B;
}
