// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a frozen local passed down a recursion, and one new frozen local per level passed to the next
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

static int down(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return *p;
  }
  return down(p, n - 1);
}

static int copies(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return *p;
  }
  const int k = *p;
  return copies(&k, n - 1);
}

int use(void)
    CERASTES_ENSURES(r, r == 8)
{
  const int k = 4;
  return down(&k, 3) + copies(&k, 3);
}
