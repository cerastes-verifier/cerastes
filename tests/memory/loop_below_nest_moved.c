// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6, question 2263: a loop from 1 stores v[i].x, and a loop nested in it only moves i and touches no element, so it has no pair of its own; the written invariants give only 0 <= i, and the outer loop's i0 <= i can be kept only by the line that the nested loop carries for it (also through a middle loop that only holds the loop that moves i)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int two(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  int j = 0;
  int n = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    if (i < 3) {
      v[i].x = 5;
    }
    j = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (i < 3) {
        i = i + 1;
      }
      j = j + 1;
    }
    n = n + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}

int three(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 0;
  int m = 0;
  int n = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    if (i < 4) {
      v[i].x = 5;
    }
    j = 0;
    CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      m = 0;
      CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= m && m <= 2)
      CERASTES_DECREASES(2 - m)
      while (m < 2) {
        if (i < 4) {
          i = i + 1;
        }
        m = m + 1;
      }
      j = j + 1;
    }
    n = n + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}

int main(void)
{
  int r = two() * 0;
  r = r + three() * 0;
  return r;
}
