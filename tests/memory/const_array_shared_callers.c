// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two functions that read the same K, called one after the other and in one expression: each call gives its group back, so main's group is intact
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {1, 2, 3, 4};

int low(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int high(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[3 - i];
}

int main(void)
{
  int a = low(0);
  int b = high(0);
  int c = low(1) + high(1);
  CERASTES_CHECK(1 <= a && a <= 4 && 1 <= b && b <= 4);
  CERASTES_CHECK(2 <= c && c <= 8);
  CERASTES_CHECK(K[0] + K[3] == 5);
  (void)a;
  (void)b;
  (void)c;
  return 0;
}
