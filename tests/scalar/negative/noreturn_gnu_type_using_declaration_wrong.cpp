// expect: error postcondition @ L28
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_using_declaration.cpp
// Pins: the twin of noreturn_gnu_type_using_declaration: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cstdlib>
#include <cerastes.h>

using std::exit;

namespace stop
{
using ::abort;
}

int f(int x)
    CERASTES_ENSURES(r, r == 0)
{
  using std::abort;
  if (x > 0)
  {
    exit(1);
  }
  if (x < -1)
  {
    stop::abort();
  }
  return x;  // <- fails
}

int main()
{
  return f(0);
}
