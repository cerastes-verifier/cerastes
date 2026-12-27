// expect: rejected cerastes-unsupported_pragma @ L21
// expect: rejected cerastes-unsupported_pragma @ L36
// expect: rejected cerastes-unsupported_pragma @ L44
// expect: rejected cerastes-unsupported_pragma @ L45
// expect: rejected cerastes-unsupported_pragma @ L46
// expect: rejected cerastes-unsupported_pragma @ L47
// expect: rejected cerastes-unsupported_pragma @ L48
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment: the list is closed: every pragma that the front end accepts in silence and that is not on it is refused, by no name of its own (`GCC unroll` and `GCC novector` change no meaning and are refused too). The file-scope ones stand after the function so that no attribute of the pragma lands on it. `GCC target` makes an attribute and has negative/pragma_gcc_target.c
// Pre-registered from record 0017 (the amendment of 2026-12-26) and table T-P before the code
#include <cerastes.h>

int unrolled(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
#pragma GCC unroll 4
  while (i < n)
  {
    i += 1;
  }
  return i;
}

int not_vectorized(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
#pragma GCC novector
  while (i < n)
  {
    i += 1;
  }
  return i;
}

#pragma GCC push_options
#pragma GCC pop_options
#pragma GCC visibility push(hidden)
#pragma GCC visibility pop
#pragma STDC FP_CONTRACT ON
