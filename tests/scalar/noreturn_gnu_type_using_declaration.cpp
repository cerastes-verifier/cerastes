// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8): a using-declaration of such a function, at namespace and at block scope, is no refused mention, and the call through it ends the path as before.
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
  if (x < 0)
  {
    stop::abort();
  }
  return x;  // <- fails
}

int main()
{
  return f(0);
}
