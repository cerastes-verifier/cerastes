// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6): `assert(x < INT_MAX)` is read: the name with another spelling is only written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <assert.h>
#include <limits.h>

int f(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x)
{
  assert(x < INT_MAX);
  return x;  // <- fails
}

int main(void)
{
  return f(0);
}
