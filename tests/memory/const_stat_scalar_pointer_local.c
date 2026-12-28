// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `&K` as the initial value of pointer locals (record 0075 item 6 (iv)), read at one place and in a loop of a function
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 3;

int triple(void)
    CERASTES_ENSURES(r, r == 9)
{
  const int *p = &K;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == 3 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *p;
    i++;
  }
  return s;
}

int main(void)
{
  const int *p = &K;
  int a = *p;
  int b = triple();
  CERASTES_CHECK(a == 3 && b == 9);
  (void)(a + b);
  return 0;
}
