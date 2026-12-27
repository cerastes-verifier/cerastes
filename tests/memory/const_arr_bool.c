// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `static const` array of `bool` of static storage: its listed and zero-filled elements are known, a loop counts them, a range lend reads them
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const bool F[5] = {true, false, true};

static int at(const bool *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == (p[i] ? 1 : 0))
{
  (void)n;
  return p[i] ? 1 : 0;
}

int ones(void)
    CERASTES_ENSURES(r, r == 2)
{
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && c == (i == 0 ? 0 : i <= 2 ? 1 : 2))
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    c = c + (F[i] ? 1 : 0);
    i = i + 1;
  }
  return c;
}

int main(void)
{
  bool z = F[4];
  int n = ones();
  int f = at(F, 5, 2);
  CERASTES_CHECK(F[0] && !F[1] && F[2] && !F[3] && !F[4]);
  return (n - 2) + (f - 1) + (z ? 1 : 0);
}
