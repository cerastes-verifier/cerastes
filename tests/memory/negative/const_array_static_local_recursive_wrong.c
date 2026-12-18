// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/const_array_static_local_recursive.c
// Pins: the postcondition r == 10 * n is wrong at n == 0 (the first return gives 10): that return fails; the second return is provable (the recursive call gives 10 * (n - 1), the step adds 10), so one designed error (S61's ro_static_rec_wrongens_fail)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
// Corrected after its first run (question 160): the first run (edg-backend-c4, Silicon) reported only the first return's error: the second return is provable from the recursive call's postcondition, so its row is dropped; one designed error
#include <cerastes.h>
#include <stddef.h>
int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 4)
    CERASTES_ENSURES(r, r == 10 * n)
    CERASTES_DECREASES(n)
{
  static const int T[4] = {10, 20, 30, 40};
  if (n == 0) {
    return T[0];  // <- here
  }
  int p = f(n - 1);
  return p + (T[n] - T[n - 1]);
}

int main(void)
{
  int v = f(3);
  (void)v;
  return 0;
}
