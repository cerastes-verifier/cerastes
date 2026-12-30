// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6, question 2266: a loop whose index starts at the literal 0 gets no pair: nothing lies below 0, the user writes the bound 0 <= i, and no element value is claimed after it. A loop from 0 over another array inside a loop from 1 does not take v[0].x from the outer loop
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int fill(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[3] = {{9, 2}, {9, 4}, {9, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = i;
    i = i + 1;
  }
  return i + v[0].y * 0;
}

int nest(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  struct P w[3] = {{1, 1}, {1, 1}, {1, 1}};
  int i = 1;
  int j = 0;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    CERASTES_INVARIANT(0 <= j && j <= 3)
    CERASTES_DECREASES(3 - j)
    for (j = 0; j < 3; j++) {
      w[j].x = j;
    }
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x + w[0].y * 0;
}

int main(void)
{
  int r = fill() * 0;
  r = r + nest();
  return r;
}
