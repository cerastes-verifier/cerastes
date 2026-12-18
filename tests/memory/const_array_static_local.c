// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: static const int T[3] in two functions with the same name: two distinct read-only blocks (GB_f__T, GB_g__T), each read at a variable index; main checks both
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int f(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  static const int T[3] = {1, 2, 3};
  return T[i];
}

int g(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 10 <= r && r <= 30)
{
  static const int T[3] = {10, 20, 30};
  return T[i];
}

int main(void)
{
  int a = f(1);
  int b = g(1);
  CERASTES_CHECK(1 <= a && a <= 3);
  CERASTES_CHECK(10 <= b && b <= 30);
  (void)a;
  (void)b;
  return 0;
}
