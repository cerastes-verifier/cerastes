// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// verify-options: '-DMYMAX=UINTMAX_C(5)'
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) a macro of the command line with the accepted shape stays refused: the amended form is for system macros only
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <stdint.h>

#if MYMAX > 0  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN_A;
}
