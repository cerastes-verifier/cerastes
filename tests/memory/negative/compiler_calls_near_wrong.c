// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/compiler_calls_near.c
// Pins: 0076 item 8, question 838: the twin of compiler_calls_near.c: the names that stay accepted are still verified.
#include <cerastes.h>

static int my_memmove(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

static int strlength(int x)
    CERASTES_ENSURES(r, r == x)
{
  static int memmove = 0;
  memmove = x;
  return memmove;
}

static void memmove_down(int* a, int n)
    CERASTES_REQUIRES(1 <= n && n <= 64 && cerastes_owns_range(a, n + 1) && a[1] == 1)
    CERASTES_ENSURES(cerastes_owns_range(a, n + 1) && a[0] == 1)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n && (k != 0 || a[1] == 1) && (k == 0 || a[0] == 1))
  CERASTES_DECREASES(n - k)
  for (; k < n; ++k)
  {
    a[k] = a[k + 1];
  }
}

int main(void)
{
  int a[65] = {0};
  a[1] = 1;
  memmove_down(a, 64);
  int memmove = my_memmove(strlength(2));
  CERASTES_CHECK(a[0] == 1 && memmove == 3);  // <- here
  return a[0] == 1 && memmove == 2 ? 0 : 1;
}
