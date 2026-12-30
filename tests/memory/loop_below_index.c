// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6 (which lifts the false alarm of record 0064 item 10, question 318): a loop from i == 1 that stores v[i].x keeps v[0].x, the elements below the value of the index at the loop's entry. Until item 6 a store to v[i].x reached every place of the field x, so the automatic conjuncts kept no value of x and the check below failed (this test was that pinned false alarm)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return i + v[0].y * 0;
}

int main(void)
{
  return tail() * 0;
}
