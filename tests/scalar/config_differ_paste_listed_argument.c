// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6): a name with another spelling handed to a macro that pastes its other argument, `DECL(1, INT_MAX)`, is read.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <limits.h>

#define DECL(num, val) int var_##num = val;

int f(void)
    CERASTES_ENSURES(r, r == INT_MAX)
{
  DECL(1, INT_MAX)
  return var_1;  // <- fails
}

int main(void)
{
  return 0;
}
