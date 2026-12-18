// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a static const local in a recursive function: the group is exhaled and returned at each call (S61 (b)'s ro_static_rec): f(n) = T[0] + (T[n] - T[n-1]) summed along the recursion
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 4)
    CERASTES_ENSURES(r, r == 10 * (n + 1))
    CERASTES_DECREASES(n)
{
  static const int T[4] = {10, 20, 30, 40};
  if (n == 0) {
    return T[0];
  }
  int p = f(n - 1);
  return p + (T[n] - T[n - 1]);
}

int main(void)
{
  int v = f(3);
  CERASTES_CHECK(v == 40);
  (void)v;
  return 0;
}
