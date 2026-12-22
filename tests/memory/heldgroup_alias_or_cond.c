// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: C2's narrowness: `if (p == q || c == 1)` does not test the alias, so the lend keeps the own amount; a test that took the equality under `||` would send this correct program to the internal check
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: verifies in both modes (as today)
#include <cerastes.h>
#include <stddef.h>

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

char f(const char *p, int c)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *q = "abc";
  char v = 0;
  if (p == q || c == 1) {
    v = get(p);
  }
  return v;
}

int main(void)
{
  return 0;
}
