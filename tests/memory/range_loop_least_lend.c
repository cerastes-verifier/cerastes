// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6 with item 3: a lend inside the body of a loop whose entry holds the range at its least share (a keeping call before the loop)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000)
{
  [[maybe_unused]] int a = p[1];
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i && a == p[1]) CERASTES_DECREASES(n - i) while (i < n) {
    int r = peek(p, n);
    (void)r;
    CERASTES_CHECK(a == p[1]);
    i++;
  }
  CERASTES_CHECK(a == p[1]);
  return s;
}
