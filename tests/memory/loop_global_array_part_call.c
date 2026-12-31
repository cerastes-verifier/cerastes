// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 1: a function that holds only the array part of a structure global: a callee in the loop that takes the part must give it back (the back-edge permission row of the range place)
#include <cerastes.h>
#include <stddef.h>

struct s {
  int a[4];
};

struct s gs;

void eat(void)
    CERASTES_REQUIRES(cerastes_owns(gs.a))
    CERASTES_ENSURES(cerastes_owns(gs.a));

void f(void)
    CERASTES_REQUIRES(cerastes_owns(gs.a))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (i == 2) {
      eat();
    }
    i++;
  }
}
