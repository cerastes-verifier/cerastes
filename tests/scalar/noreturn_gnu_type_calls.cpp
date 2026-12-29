// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8): a direct call of `exit`, `abort` and `std::exit`, the ordinary use of these functions, is no refused mention, and each path ends at it as before.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cstdlib>
#include <cerastes.h>

int zero_or_exit(int x)
    CERASTES_ENSURES(r, r == 0)
{
  if (x != 0)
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
