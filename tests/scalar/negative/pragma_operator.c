// expect: rejected cerastes-preprocessor_state_change @ L18
// expect: rejected cerastes-preprocessor_state_change @ L9
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment, item 4: a `_Pragma` in a verified file stays refused whole (0074 item 18; question 1038), so `GCC ivdep` through `_Pragma`, written before a loop or in a macro, never passes: refused at the operator's own line (the macro's definition, not its use)
// Pre-registered from record 0074 item 18 and record 0017 before the code
#include <cerastes.h>

#define IVDEP _Pragma("GCC ivdep")

int direct(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  _Pragma("GCC ivdep")
  while (i < n)
  {
    i += 1;
  }
  return i;
}

int through_macro(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  IVDEP
  while (i < n)
  {
    i += 1;
  }
  return i;
}
