// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected pragma_* tests (a rejected twin does not count for the twin rule)
// Pins: 0017, the amendment, item 3: skipped in both readings also inside a macro's arguments (`#if 0`), and under `#ifndef __CERASTES__` (the pages say so: the front end does not read it, a native build does)
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code: verifies
#include <cerastes.h>

#define ID(...) __VA_ARGS__

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
#ifndef __CERASTES__
#pragma GCC unroll 1
#endif
  while (i < n)
  {
    i += 1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  ID(
#if 0
#pragma GCC ivdep
#endif
  while (j < n)
  {
    j += 1;
  }
  )
  return i + j - n;
}
