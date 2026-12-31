// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6: a global array of structures in main keeps the elements below the growing index through a loop that writes ga[i].x from 1
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P ga[4];

int main(void)
{
  ga[0].x = 3;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    ga[i].x = 7;
    i++;
  }
  CERASTES_CHECK(ga[0].x == 3);
  return ga[0].y * 0;
}
