// expect: error postcondition @ L16
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_audit4_comparisons.cpp
// Pins: the twin of noreturn_gnu_type_audit4_comparisons: one path returns another value, so the accepted program is really verified as written.
// Written for Audit X4's finding on record 0011 (8), before instance F's fix was run on it.
#include <err.h>
#include <cerastes.h>

int f(int err)
    CERASTES_REQUIRES(0 <= err && err < 100)
    CERASTES_ENSURES(r, r == err)
{
  int i = 0;
  if (i < err)
  {
    return i;  // <- fails
  }
  if (err < 0)
  {
    return 0;
  }
  if (i > err)
  {
    return 1;
  }
  return err;
}

int main()
{
  return f(0);
}
