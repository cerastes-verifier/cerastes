// expect: rejected cerastes-unsupported_pragma @ L19
// mode: c23, c++20
// twin: tests/scalar/pragma_skipped_group_ok.c
// Pins: 0017, the amendment, item 3 (both readings): a pragma inside a macro's arguments that is live only in the erased reading (`#ifndef CERASTES_ATTRIBUTES_`, what an ordinary compiler reads) shows in neither preprocessed output, so only the listing of the erased reading finds it live. Reading the annotated listing alone would exempt it
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code
#include <cerastes.h>

#define ID(...) __VA_ARGS__

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  ID(
#ifndef CERASTES_ATTRIBUTES_
#pragma GCC ivdep
#endif
  while (i < n)
  {
    i += 1;
  }
  )
  return i;
}
