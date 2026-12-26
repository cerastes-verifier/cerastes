// expect: rejected cerastes-unsupported_pragma @ L20
// expect: rejected cerastes-unsupported_pragma @ L35
// expect: rejected cerastes-unsupported_pragma @ L52
// expect: rejected cerastes-unsupported_pragma @ L70
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment, item 3 (the carrier is the text): every way of writing the directive that gcc honours is found: `%:pragma`, a comment over two lines between its words, inside a macro's arguments, and there inside `#if 1`. The front end's preprocessed output loses all of them; accepted, `GCC ivdep` would pass
// Pre-registered from record 0017 and table T-P before the code
#include <cerastes.h>

#define ID(...) __VA_ARGS__

int digraph(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
%:pragma GCC ivdep
  while (i < n)
  {
    i += 1;
  }
  return i;
}

int comment_over_lines(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
#pragma GCC /* a comment that runs
   onto the next line */ ivdep
  while (i < n)
  {
    i += 1;
  }
  return i;
}

int macro_argument(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  ID(
#pragma GCC ivdep
  while (i < n)
  {
    i += 1;
  }
  )
  return i;
}

int macro_argument_live_group(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  ID(
#if 1
#pragma GCC ivdep
#endif
  while (i < n)
  {
    i += 1;
  }
  )
  return i;
}
