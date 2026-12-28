// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `return`, a `break` and a `goto` out that stand before the declaration state `write` as before, and a loop before it
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  if (n == 0) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 2) {
      break;
    }
    i++;
  }
  if (n > 5) {
    goto out;
  }
  {
    struct item a = {n, 1};
    CERASTES_CHECK(a.count == 1);
    return a.count;
  }
out:
  return 0;
}

int main(void)
{
  int u = f(0);
  int v = f(3);
  int w = f(7);
  if (u != 0 || v != 1 || w != 0) {
    return 1;
  }
  return 0;  // end
}
