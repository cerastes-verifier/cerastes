// expect: rejected cerastes-unsupported_pragma @ L17
// expect: rejected cerastes-unsupported_pragma @ L30
// expect: frontend-warning pragma_must_precede_statement @ L30
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment: `#pragma GCC ivdep` is refused whether it stands between the loop's annotations and the loop (EDG says nothing; g++ sees it directly before the loop) or before them (EDG warns #607 and drops it, and a compiler for which the annotations are nothing still sees it directly before the loop). Accepted, a program verifies whose binary g++ may compile with the iterations reordered
// Pre-registered from record 0017 (the amendment of 2026-12-26) and M5b's notes F-A before the code
#include <cerastes.h>

int after_annotations(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
#pragma GCC ivdep
  while (i < n)
  {
    i += 1;
  }
  return i;
}

int before_annotations_loop(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
#pragma GCC ivdep
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    i += 1;
  }
  return i;
}
