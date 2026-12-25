// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a frozen scalar and a frozen array declared in a loop body are given back by `break`, `continue` and `return` out of the body, and by its closing brace
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int body(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    const int c = i;
    const int a[2] = {i, 1};
    if (get(&c) == 5) {
      break;
    }
    if (a[0] == 3) {
      i++;
      continue;
    }
    if (a[1] == 0) {
      return c;
    }
    i++;
  }
  return i;
}
