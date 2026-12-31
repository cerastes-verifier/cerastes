// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6, question 2263: nests of two and of three loops whose innermost loop moves the index and stores v[i].x keep v[0].x in every loop of the nest: each inner loop, which forgets i at its head, carries i0 <= i for each enclosing loop's ghost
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
  CERASTES_INVARIANT(1 <= i && i <= 3 && 0 <= j && j <= 2)
  CERASTES_DECREASES(2 - j)
  while (j < 2) {
    CERASTES_INVARIANT(1 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      v[i].x = 5;
      i = i + 1;
    }
    j = j + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}

int three(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 0;
  int n = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    j = 0;
    CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      CERASTES_INVARIANT(1 <= i && i <= 4)
      CERASTES_DECREASES(4 - i)
      while (i < 4) {
        v[i].x = 5;
        i = i + 1;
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
