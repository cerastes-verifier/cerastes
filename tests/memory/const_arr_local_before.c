// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: `return`, `break` and `goto` out that stand before the declaration of a frozen local array, and a loop before it
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
    CERASTES_ENSURES(r, r >= 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 1) {
      return 1;
    }
    if (n == 7) {
      goto out;
    }
    const bool b[1] = {true};
    const struct P t[1] = {{1, 2}};
    i = i + (b[0] ? t[0].x : 2);
  }
out:
  return 0;
}

int main(void)
{
  return f(0);
}
