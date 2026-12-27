// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) the amended form is for system macros only: a macro of the program whose list is one use of a constant macro of <stdint.h> stays refused (`UINTMAX_C` is glibc's and Apple's alike)
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <stdint.h>

#define MYMAX UINTMAX_C(5)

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
