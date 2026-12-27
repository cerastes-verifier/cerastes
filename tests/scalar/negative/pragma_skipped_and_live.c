// expect: rejected cerastes-unsupported_pragma @ L19
// mode: c23, c++20
// twin: tests/scalar/pragma_skipped_group_ok.c
// Pins: 0017, the amendment, item 3 (the exemption is per line, never per text): the same off-list pragma line stands twice, once in a skipped group and once live: the live one alone is refused. Exempting by the text of the line, or by the first occurrence, would accept the live `GCC ivdep`
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code
#include <cerastes.h>

#if 0
#pragma GCC ivdep
#endif

int f(int n)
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
