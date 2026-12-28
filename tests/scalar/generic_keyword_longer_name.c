// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C6, question 2016: the refusal is of the exact name `__generic`: a longer identifier is accepted
// Pre-registered from record 0084 (C1, C3) before half B's encoder exists
#include <cerastes.h>

int f(int n)
    CERASTES_ENSURES(r, r == n)
{
  int my__generic = n;
  return my__generic;
}
