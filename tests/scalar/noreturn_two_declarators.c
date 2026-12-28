// expect: verified
// expect: native-ok
// c-only: _Noreturn is the C11 keyword; C++ has no such keyword (the attribute is [[noreturn]])
// Pins: 0015 item 1 and the fork's 0037: `_Noreturn` before two declarators declares both functions not to return (the front end before 0037 crashed on the program). Each definition leaves the specifier out, so only the shared declaration can give it. Twin: negative/noreturn_two_declarators_returns.c
#include <stdlib.h>
#include <cerastes.h>

_Noreturn void bail(void), stop(void);

void bail(void)
{
  abort();
}

void stop(void)
{
  abort();
}

int checked_div(int a, int b)
    CERASTES_REQUIRES(-1000 <= a && a <= 1000 && -1000 <= b && b <= 1000)
    CERASTES_ENSURES(r, b > 0 && r == a / b)
{
  if (b == 0) {
    bail();
  }
  if (b < 0) {
    stop();
  }
  return a / b;
}
