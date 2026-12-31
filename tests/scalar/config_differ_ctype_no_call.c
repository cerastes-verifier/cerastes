// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6): <ctype.h> used with no call and no condition on its 13 names; a local of the name `toupper` is code, which is read as before.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <ctype.h>

int f(int x)
    CERASTES_REQUIRES(x == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int toupper = x;
  return toupper;  // <- fails
}

int main(void)
{
  return 0;
}
