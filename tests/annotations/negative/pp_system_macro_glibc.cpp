// expect: rejected cerastes-preprocessor_state_change @ L12
// mode: c++20; platform: linux
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: record 0074 item 18, widening 2: a system macro that is `_Pragma` of a pragma that changes the reading, written by the program. libc++'s `_LIBCPP_PUSH_MACROS` is pinned by pp_system_macro_libcxx.cpp; libstdc++ has no `_Pragma` macro a program would write (its `_PSTL_PRAGMA_*` stop in the front end at the unknown `omp simd` pragma), so the same widening is pinned for glibc's `__glibc_macro_warning1`. Both libraries: not tied.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
#include <cstdlib>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  __glibc_macro_warning1(GCC ivdep)  // <- here
  for (int i = 0; i < 1; ++i)
  {
  }
  return 1;
}
