// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6: an unsigned index that is a parameter, moved under a test that bounds it, keeps v[0].x
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(unsigned int i)
    CERASTES_REQUIRES(1U <= i && i <= 4U)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int n = 0;
  CERASTES_INVARIANT(1U <= i && i <= 4U && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    if (i < 4U) {
      v[i].x = 7;
      i++;
    }
    n++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}

int main(void)
{
  return tail(1U);
}
