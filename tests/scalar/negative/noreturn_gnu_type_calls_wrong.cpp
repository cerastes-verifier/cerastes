// expect: error postcondition @ L16
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_calls.cpp
// Pins: the twin of noreturn_gnu_type_calls: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cstdlib>
#include <cerastes.h>

int zero_or_exit(int x)
    CERASTES_ENSURES(r, r == 0)
{
  if (x > 0)
  {
    exit(1);
  }
  return x;  // <- fails
}

int zero_or_abort(int x)
    CERASTES_ENSURES(r, r == 0)
{
  if (x != 0)
  {
    abort();
  }
  return x;
}

int zero_or_std_exit(int x)
    CERASTES_ENSURES(r, r == 0)
{
  if (x != 0)
  {
    std::exit(1);
  }
  return x;
}

int main()
{
  return zero_or_exit(0) + zero_or_abort(0) + zero_or_std_exit(0);
}
