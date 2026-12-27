// expect: rejected cerastes-preprocessor_state_change @ L16
// mode: c23, c++20; platform: linux
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074, the amendment, item 18 rule 2: glibc's `__glibc_macro_warning1(message)` is `_Pragma (#message)`, so a program that invokes it runs `GCC ivdep` with a chain of system macros only. Today the scan refuses the macro's name, so this pins the scan; for this program the reader of the events is reachable only through its self-test hook. Platform: linux only (decision 0031)
// Pre-registered from the advisor's read of 2026-12-26 (F1) before the code
#include <cerastes.h>
#include <stdio.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  __glibc_macro_warning1(GCC ivdep)
  while (i < n)
  {
    i += 1;
  }
  return i;
}
